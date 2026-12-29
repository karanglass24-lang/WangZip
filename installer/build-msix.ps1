[CmdletBinding()]
param(
    [Parameter(Mandatory)] [string]$PublishDirectory,
    [string]$CertificateThumbprint,
    [switch]$UnsignedTest,
    # Microsoft Store 제출용: 서명하지 않습니다(Store가 다시 서명). 값은 Partner Center의 "제품 ID" 화면에서 가져옵니다.
    [switch]$Store,
    [string]$IdentityName,
    [string]$Publisher,
    [string]$PublisherDisplayName,
    # Store 규칙: 첫 자리는 0이 아니고 마지막 자리는 0이어야 합니다.
    [ValidatePattern('^[1-9]\d*\.\d+\.\d+\.0$')] [string]$StoreVersion = '1.0.0.0'
)

$ErrorActionPreference = 'Stop'
if (@([bool]$CertificateThumbprint, [bool]$UnsignedTest, [bool]$Store).Where({ $_ }).Count -ne 1) {
    throw 'Specify exactly one of -CertificateThumbprint, -UnsignedTest or -Store.'
}
if ($Store -and !($IdentityName -and $Publisher -and $PublisherDisplayName)) {
    throw '-Store requires -IdentityName, -Publisher and -PublisherDisplayName.'
}

$root = Split-Path $PSScriptRoot -Parent
$source = (Resolve-Path -LiteralPath $PublishDirectory).Path
$exe = Join-Path $source 'WangZip.exe'
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) { throw "WangZip.exe not found in $source" }
$version = [Reflection.AssemblyName]::GetAssemblyName((Join-Path $source 'WangZip.dll')).Version.ToString()

$kits = Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10\bin'
$sdk = Get-ChildItem -LiteralPath $kits -Directory |
    Where-Object { Test-Path (Join-Path $_.FullName 'x64\makeappx.exe') } |
    Sort-Object { [version]$_.Name } -Descending | Select-Object -First 1
if (!$sdk) { throw 'Windows SDK with MakeAppx is required.' }
$makeappx = Join-Path $sdk.FullName 'x64\makeappx.exe'
$signTool = Join-Path $sdk.FullName 'x64\signtool.exe'

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'Visual Studio C++ x64 build tools are required.' }
$vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars64.bat'

[xml]$manifest = Get-Content -LiteralPath (Join-Path $PSScriptRoot 'msix\AppxManifest.xml') -Raw
$manifest.Package.Identity.Version = $version
$suffix = ''
if ($Store) {
    $manifest.Package.Identity.Name = $IdentityName
    $manifest.Package.Identity.Publisher = $Publisher
    $manifest.Package.Identity.Version = $StoreVersion
    $manifest.Package.Properties.PublisherDisplayName = $PublisherDisplayName
    $version = $StoreVersion
    $suffix = '-store'
} elseif ($UnsignedTest) {
    $manifest.Package.Identity.Publisher += ', OID.2.25.311729368913984317654407730594956997722=1'
    $suffix = '-test'
} else {
    $cert = Get-Item -LiteralPath "Cert:\CurrentUser\My\$CertificateThumbprint"
    $manifest.Package.Identity.Publisher = $cert.Subject
}

$work = Join-Path ([IO.Path]::GetTempPath()) ('wangzip-msix-' + [Guid]::NewGuid())
$stage = Join-Path $work 'package'
$logos = Join-Path $stage 'PackageAssets'
New-Item -ItemType Directory -Path $logos | Out-Null
try {
    Get-ChildItem -LiteralPath $source | Copy-Item -Destination $stage -Recurse
    $manifest.Save((Join-Path $stage 'AppxManifest.xml'))

    Add-Type -AssemblyName System.Drawing
    $icon = [Drawing.Image]::FromFile((Join-Path $root 'src\WangZip.App\Assets\app-icon.png'))
    try {
        foreach ($logo in @{StoreLogo = 50; Square150x150Logo = 150; Square44x44Logo = 44}.GetEnumerator()) {
            $image = [Drawing.Bitmap]::new($icon, $logo.Value, $logo.Value)
            try { $image.Save((Join-Path $logos ($logo.Key + '.png')), [Drawing.Imaging.ImageFormat]::Png) }
            finally { $image.Dispose() }
        }
    } finally {
        $icon.Dispose()
    }

    $cpp = Join-Path $PSScriptRoot 'msix\ExplorerCommand.cpp'
    $exports = Join-Path $PSScriptRoot 'msix\ExplorerCommand.def'
    $compile = Join-Path $work 'compile.cmd'
    Set-Content -LiteralPath $compile -Encoding Ascii -Value @(
        "@call `"$vcvars`" || exit /b 1",
        "@cd /d `"$work`" || exit /b 1",
        "@cl /nologo /W4 /WX /O2 /utf-8 /std:c++17 /EHsc /MT /LD `"$cpp`" /link /OUT:`"$stage\WangZipExplorer.dll`" /DEF:`"$exports`" shlwapi.lib ole32.lib"
    )
    & cmd.exe /d /c $compile
    if ($LASTEXITCODE) { throw 'Failed to build the Explorer command.' }

    $package = Join-Path $work "WangZip-$version-win-x64$suffix.msix"
    & $makeappx pack /d $stage /p $package | Select-Object -Last 8
    if ($LASTEXITCODE) { throw 'MakeAppx failed.' }
    if ($CertificateThumbprint) {
        & $signTool sign /fd SHA256 /sha1 $CertificateThumbprint $package
        if ($LASTEXITCODE) { throw 'MSIX signing failed.' }
    }
    $output = Join-Path $root 'artifacts'
    New-Item -ItemType Directory -Force -Path $output | Out-Null
    Copy-Item -LiteralPath $package -Destination $output -Force
    Write-Host (Join-Path $output (Split-Path $package -Leaf))
} finally {
    Remove-Item -LiteralPath $work -Recurse -Force
}
