#include <windows.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <wrl.h>
#include <memory>
#include <string>

using Microsoft::WRL::ClassicCom;
using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Make;
using Microsoft::WRL::RuntimeClass;
using Microsoft::WRL::RuntimeClassFlags;

namespace
{
    // Keep in sync with AppxManifest.xml.
    const CLSID CommandId = { 0x892d5f13, 0x908b, 0x4076, { 0xba, 0x61, 0x2f, 0xd2, 0x45, 0xe3, 0x84, 0x4a } };
    HINSTANCE module;

    std::wstring AppPath()
    {
        wchar_t path[MAX_PATH]{};
        const DWORD length = GetModuleFileNameW(module, path, ARRAYSIZE(path));
        if (length == 0 || length == ARRAYSIZE(path))
            return {};
        std::wstring result(path, length);
        result.resize(result.find_last_of(L'\\') + 1);
        return result + L"WangZip.exe";
    }

    bool ArchivePath(IShellItemArray* items, DWORD index, std::wstring& path)
    {
        ComPtr<IShellItem> item;
        SFGAOF attributes{};
        // Explorer classifies ZIP files as both folders and streams.
        constexpr SFGAOF fileStream = SFGAO_FILESYSTEM | SFGAO_STREAM;
        if (FAILED(items->GetItemAt(index, &item)) ||
            FAILED(item->GetAttributes(fileStream, &attributes)) ||
            (attributes & fileStream) != fileStream)
            return false;

        PWSTR name = nullptr;
        if (FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &name)))
            return false;
        std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> owned(name, CoTaskMemFree);
        for (const wchar_t* supported : { L".zip", L".7z", L".rar", L".tar", L".gz", L".tgz", L".bz2", L".xz" })
        {
            if (CompareStringOrdinal(PathFindExtensionW(name), -1, supported, -1, TRUE) == CSTR_EQUAL)
            {
                path = name;
                return true;
            }
        }
        return false;
    }

    class ExtractCommand final : public RuntimeClass<RuntimeClassFlags<ClassicCom>, IExplorerCommand>
    {
    public:
        IFACEMETHODIMP GetTitle(IShellItemArray* items, PWSTR* title) override
        {
            DWORD count = 0;
            if (items) items->GetCount(&count);
            const bool korean = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_KOREAN;
            return SHStrDupW(korean ? (count > 1 ? L"왕집: 모두 풀기" : L"왕집: 여기에 풀기")
                                   : (count > 1 ? L"WangZip: Extract all" : L"WangZip: Extract here"), title);
        }

        IFACEMETHODIMP GetIcon(IShellItemArray*, PWSTR* icon) override try
        {
            const auto path = AppPath();
            return path.empty() ? E_FAIL : SHStrDupW((path + L",0").c_str(), icon);
        }
        catch (...) { return E_OUTOFMEMORY; }

        IFACEMETHODIMP GetState(IShellItemArray* items, BOOL, EXPCMDSTATE* state) override try
        {
            *state = ECS_HIDDEN;
            DWORD count = 0;
            if (!items || FAILED(items->GetCount(&count)) || !count)
                return S_OK;
            std::wstring path;
            for (DWORD i = 0; i < count; ++i)
                if (!ArchivePath(items, i, path)) return S_OK;
            *state = ECS_ENABLED;
            return S_OK;
        }
        catch (...) { return E_OUTOFMEMORY; }

        IFACEMETHODIMP Invoke(IShellItemArray* items, IBindCtx*) override try
        {
            DWORD count = 0;
            if (!items || FAILED(items->GetCount(&count)) || !count)
                return E_INVALIDARG;

            const auto exe = AppPath();
            if (exe.empty()) return E_FAIL;
            std::wstring command = L"\"" + exe + L"\" here-extract";
            for (DWORD i = 0; i < count; ++i)
            {
                std::wstring path;
                if (!ArchivePath(items, i, path)) return E_INVALIDARG;
                command += L" \"" + path + L"\"";
                if (command.size() >= 32767) return HRESULT_FROM_WIN32(ERROR_FILENAME_EXCED_RANGE);
            }

            STARTUPINFOW startup{};
            startup.cb = sizeof(startup);
            PROCESS_INFORMATION process{};
            if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0,
                                nullptr, nullptr, &startup, &process))
                return HRESULT_FROM_WIN32(GetLastError());
            CloseHandle(process.hThread);
            CloseHandle(process.hProcess);
            return S_OK;
        }
        catch (...) { return E_OUTOFMEMORY; }

        IFACEMETHODIMP GetToolTip(IShellItemArray*, PWSTR* text) override { *text = nullptr; return E_NOTIMPL; }
        IFACEMETHODIMP GetCanonicalName(GUID* guid) override { *guid = CommandId; return S_OK; }
        IFACEMETHODIMP GetFlags(EXPCMDFLAGS* flags) override { *flags = ECF_DEFAULT; return S_OK; }
        IFACEMETHODIMP EnumSubCommands(IEnumExplorerCommand** commands) override { *commands = nullptr; return E_NOTIMPL; }
    };

    class Factory final : public RuntimeClass<RuntimeClassFlags<ClassicCom>, IClassFactory>
    {
    public:
        IFACEMETHODIMP CreateInstance(IUnknown* outer, REFIID iid, void** result) override
        {
            *result = nullptr;
            if (outer) return CLASS_E_NOAGGREGATION;
            const auto command = Make<ExtractCommand>();
            return command ? command.CopyTo(iid, result) : E_OUTOFMEMORY;
        }

        IFACEMETHODIMP LockServer(BOOL) override { return S_OK; }
    };
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, void*)
{
    if (reason == DLL_PROCESS_ATTACH) module = instance;
    return TRUE;
}

STDAPI DllGetClassObject(REFCLSID clsid, REFIID iid, void** result)
{
    *result = nullptr;
    if (clsid != CommandId) return CLASS_E_CLASSNOTAVAILABLE;
    const auto factory = Make<Factory>();
    return factory ? factory.CopyTo(iid, result) : E_OUTOFMEMORY;
}

STDAPI DllCanUnloadNow()
{
    return S_FALSE;
}
