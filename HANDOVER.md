# WangZip (왕집) 인수인계서

**마지막 갱신**: 2026-12-10 (KST) — v0.9.2 릴리스 완료 반영
**작업 공간**: `D:\llm\zip`
**저장소**: https://github.com/karanglass24-lang/WangZip (GPL-3.0)

---

## 0. 30초 요약

- Windows 11 우선, .NET 10 / WPF 기반 오픈소스 압축 프로그램입니다. ZIP은 직접 구현, 7z·RAR·TAR은 SharpCompress를 사용합니다.
- **최신 공개 릴리스는 [v0.9.2](https://github.com/karanglass24-lang/WangZip/releases/tag/v0.9.2)**입니다. 실제 탐색기로 드래그해 풀기, 실패한 압축 파일 재시도, 일괄 풀기 진행률을 개선했습니다.
- v0.9.2 Release 빌드는 **경고 0 / 오류 0**, 자동 테스트는 **Core 92개 + App 12개 통과**입니다. 실제 탐색기 드롭과 실패 항목 재시도도 별도로 확인했습니다.
- **Windows 11 첫 우클릭 메뉴는 별도 MSIX용**입니다. 확장 DLL과 MSIX 빌드는 검증했지만, 배포용 서명이 없어 실제 메뉴 노출은 미검증입니다. 공개 설치 EXE와 포터블 ZIP에는 이 메뉴가 포함되지 않습니다.

---

## 1. 지금 저장소 상태 (가장 먼저 확인)

문서 갱신 직전에 확인한 상태입니다.

```
브랜치            main
릴리스 커밋       d7580b1  Release v0.9.2: 드래그 풀기, 실패 재시도 및 Windows 11 메뉴
origin/main       d7580b1  (동기화됨)
작업 트리         변경 없음
백업              backup/local-2026-11-20 (00fee15)
통합 브랜치       integrate/0.9.0 (9b63567)
버전              0.9.2
공개 릴리스       v0.9.2 (2026-12-10 게시)
```

> `integrate/0.9.0`과 `backup/local-2026-11-20`은 로컬에만 있는 기록용 브랜치입니다. 이후 작업은 `main`에서 진행하면 됩니다.

### v0.9.2 릴리스 완료 기록

- `v0.9.2` 태그는 `d7580b1`을 가리킵니다. [릴리스 CI `48482686193`](https://github.com/karanglass24-lang/WangZip/actions/runs/48482686193)가 성공했습니다.
- [GitHub 릴리스](https://github.com/karanglass24-lang/WangZip/releases/tag/v0.9.2)에 `WangZip-0.9.2-setup.exe`와 `WangZip-0.9.2-win-x64.zip`이 공개됐습니다.
- 직전 릴리스는 `v0.9.1` (`9c730be`)입니다. v0.9.1 이후 보고된 드래그 불가 문제의 수정은 v0.9.2에 들어갔습니다.

### 병합 기록 (v0.9.0)

| 구분 | 내용 |
|---|---|
| 백업 | `backup/local-2026-11-20` |
| 통합 브랜치 | `integrate/0.9.0` |
| 병합 | `origin/main` (v0.8.3, `70d7ef3`) |
| 충돌 파일 | `installer/wangzip.iss`, `App.xaml.cs`, `PreviewDialog.xaml(.cs)`, `MainWindow.xaml(.cs)`, `Theme.xaml` |
| 해결 방식 | 로컬 구현을 채택. 원격 v0.8.3의 드래그 안정화·테마 메뉴·탐색기 메뉴·미리보기 변경이 로컬에 모두 포함된 것을 확인한 뒤 진행 |

병합 후 확인한 원격 변경:

- `MainWindow.xaml.cs`: `EntryGrid_PreviewMouseLeftButtonUp`, `LostMouseCapture`, `_dragPreparation`, `_pendingSingleSelection`, `_sweepAnchor`, `UpdateThemeMenuChecks`, `PreviewTextFileAsync` 포함.
- `MainWindow.xaml`: 최근 파일 메뉴, 테마 메뉴, 드래그 이벤트, 드롭 강조 오버레이 포함.
- `installer/wangzip.iss`: `MUIVerb`, `ExtendedSubCommandsKey`, `CleanShellMenus`, 업그레이드/제거 정리 포함.
- `Theme.xaml`: 다크 메뉴 글자색 보정과 `AccentHoverBrush` 포함.

> 로컬 `afd8a0d`의 미리보기·최근 항목·테마·드래그 캐시·탐색기 메뉴 변경은 v0.8.2/v0.8.3과 겹칩니다. 이후에도 이 영역을 수정할 때는 원격 릴리스 동작을 기준선으로 비교하세요.

### v0.9.0 릴리스 완료 기록

| 항목 | 내용 |
|---|---|
| 릴리스 커밋 | `9b63567` (main에 fast-forward 병합 후 푸시) |
| 태그 | `v0.9.0` |
| GitHub Actions | `release` 워크플로 실행 `44735454338` 성공 (2분 44초) |
| Release URL | https://github.com/karanglass24-lang/WangZip/releases/tag/v0.9.0 |
| 설치 프로그램 | `WangZip-0.9.0-setup.exe` (73,517,913 bytes, sha256 `6166b231…3350`) |
| 포터블 ZIP | `WangZip-0.9.0-win-x64.zip` (101,922,673 bytes, sha256 `c7aa5e3e…c9d6`) |
| 릴리스 노트 | 자동 생성 대신 한국어 요약을 직접 작성. "실제 GUI 검증 일부 남음" 명시 |
| 패키지 확인 | ZIP 내 `WangZip.dll`·`cli/wangzip.dll` 어셈블리 버전 0.9.0.0, `WangZip CLI 0.9.0`, CLI로 `.7z` 생성·목록 정상 |

> 릴리스는 태그 푸시로 `release.yml` CI가 수행했습니다. `artifacts/`에 남아 있는 0.8.x 산출물은 이 릴리스와 무관합니다.

---

## 2. 빌드·테스트 현황 (2026-12-10 실행)

```powershell
.\.dotnet\dotnet.exe build WangZip.slnx -c Release
.\.dotnet\dotnet.exe test WangZip.slnx -c Release
```

| 항목 | 결과 |
|---|---|
| Release 빌드 | 경고 0, 오류 0 |
| Core 테스트 | **92 / 92 통과** |
| App UI 스모크 테스트 | **12 / 12 통과** |
| 릴리스 CI | 테스트·게시·설치 프로그램 생성·첨부 성공 |
| CI | `.github/workflows/build.yml`이 Core + App 테스트와 게시를 수행 |

> `build.ps1 -Test`는 **Core 테스트만** 실행합니다. App 테스트는 별도로 실행해야 합니다. CI(`build.yml`)는 둘 다 실행합니다.

### 별도로 확인한 동작

| 시나리오 | 확인 결과 |
|---|---|
| 탐색기로 드래그 풀기 | 단일 파일과 파일·폴더 혼합 선택을 실제 Windows 11 탐색기에 드롭하고, 대상 파일의 내용이 일치하는지 확인. 취소 후 다시 드래그도 성공 |
| 2GiB 초과 선택 | 2GiB보다 큰 크기를 선언한 검증용 ZIP에서, 확인 후 **선택한 항목만 압축 풀기**가 선택된 대화상자가 열림. 대용량 데이터 자체의 추출 시험은 아님 |
| 실패한 압축 파일 재시도 | 파일 하나는 정상, 하나는 없는 상태로 시작. 실패 창이 열린 뒤 누락 파일을 만든 다음 재시도하여 두 결과가 각각 한 번씩만 생성됨을 확인 |
| Windows 11 메뉴 확장 | 네이티브 DLL·테스트 MSIX 빌드 및 COM 명령 직접 호출 성공. 명령에 전달한 ZIP 두 개의 추출 결과 확인. MSIX 설치 및 실제 메뉴 노출은 미검증 |

---

## 3. 주요 변경 내용

### v0.9.2 — 드래그, 일괄 풀기, Windows 11 메뉴

- `MainWindow.xaml.cs`: 일반 클릭의 행 선택과 마우스 캡처를 직접 관리합니다. 드래그가 시작되면 선택 항목을 임시로 풀고 Explorer에 `FileDrop`으로 전달합니다. 2GiB 초과 시 현재 선택을 유지해 기존 선택 풀기 창을 열 수 있습니다.
- `ShellCommands.cs`: `여기에 풀기`와 `모두 풀기`는 공통 일괄 처리 경로를 사용합니다. `여기에 풀기`의 전체 성공은 팝업 없이 종료합니다. 실패 목록에는 전체 경로와 이유가 표시되며, 재시도에는 실패한 압축 파일만 전달합니다. 건너뛴 항목은 결과 창에 이유를 표시하고 자동 재시도 대상으로 삼지 않습니다.
- `ProgressDialog.xaml.cs`: 일괄 풀기에서 `현재 순번/전체 개수`와 **현재 압축 파일**의 바이트 진행률을 표시합니다. 총 바이트가 없으면 진행 막대를 비율 없이 표시합니다.
- `installer/msix/`: `IExplorerCommand`와 MSIX 등록 선언. 압축 파일 단일 선택은 **왕집: 여기에 풀기**, 다중 선택은 **왕집: 모두 풀기**로 표시하도록 구현했습니다. 명령은 지원 압축 형식으로만 이루어진 선택에서 활성화됩니다.

### v0.9.0 — 분할 ZIP, 포맷 생성, UI 개편

### 3-1. 분할 ZIP 읽기/쓰기

- 읽기: `.z01 … .zip`(PKZIP/Info-ZIP)과 `.zip.001`, `.001 …`(단순 바이트 분할)을 지원합니다.
- 첫 볼륨 또는 마지막 `.zip`을 열어도 나머지 볼륨을 자동으로 찾습니다.
- 핵심 구현:
  - `src/WangZip.Core/Zip/ZipVolumeSet.cs` — 볼륨 탐색, 볼륨별 시작 오프셋, **seek 가능한** `MultiVolumeStream`.
  - `src/WangZip.Core/Zip/ZipArchiveSource.cs` — 중앙 디렉터리의 디스크 번호/오프셋을 절대 위치로 변환.
  - `src/WangZip.Core/Zip/ZipSplitter.cs` — 만들기용 바이트 분할.
- 만들기: 압축 만들기 창의 "분할 크기"(CLI `create … --split 100M`)로 `.zip.001`, `.zip.002` …를 생성합니다. **단순 바이트 분할**이라 첫 볼륨으로 바로 열 수 있습니다.
- 분할 ZIP은 **읽기 전용**입니다(항목 추가/삭제 비활성).

### 3-2. ZIP 읽기 확장

- Deflate64(압축 방식 9)와 BZip2(12) 항목을 목록·풀기·검사에서 처리합니다.
- 테스트: `tests/WangZip.Core.Tests/ZipMethodTests.cs`.

### 3-3. 압축 풀기 옵션

- "압축 파일 이름 폴더 만들기": 만들지 않음 / 자동 / 항상.
- "전체를 푼 뒤 원본을 휴지통으로 보내기".
- 계획 로직: `src/WangZip.Core/ExtractionPlanner.cs`, 테스트: `ExtractionPlannerTests.cs`.

### 3-4. 7z / TAR 만들기

- 압축하기 창에서 형식 선택: ZIP, 7z(LZMA2), TAR, TAR.GZ, TAR.BZ2.
- 형식을 바꾸면 저장 파일 확장자도 바뀝니다.
- 암호·분할·파일명 인코딩은 **ZIP 전용**이라 다른 형식에서는 비활성화됩니다.
- CLI는 출력 파일 확장자로 형식을 정합니다(`CreateFormats.FromPath`).
- 구현: `src/WangZip.Core/SharpCompressSupport/SharpCompressWriter.cs` — 임시 파일에 쓴 뒤 교체, 취소 시 정리.
- 진입점: `ZipWriter.Create`가 `options.Format`에 따라 SharpCompressWriter로 분기합니다.

### 3-5. 일시정지와 작업 대기열

- `src/WangZip.Core/PauseGate.cs` — `AsyncLocal` 기반. 진행률 보고 지점(`ProgressThrottle.Report`)마다 확인하므로 압축·풀기·검사·삭제가 모두 일시정지됩니다.
- 진행 창에 일시정지/계속 단추, 경과/남은 시간, 대기 순번 표시.
- 여러 작업을 동시에 시작하면 `ProgressDialog`의 정적 `QueueLock`으로 하나씩 실행합니다.
- 일시정지 중에도 취소가 동작합니다.

### 3-6. 메뉴 / 도구 모음 / 환경설정

- 메뉴: 파일 / 편집 / 도구 / 보기 / 도움말.
- 도구 모음: 열기 | 압축하기 ‖ 압축 풀기 | 선택 풀기 ‖ 파일 추가 | 항목 삭제 ‖ 검사 ‖ (오른쪽) 환경설정.
- 단축키: `Del`, `Enter`, `Ctrl+W`, `Ctrl+Shift+E`, `Ctrl+,`, `Ctrl+F`, `F5` 등.
- 상태에 맞는 활성화: 파일 추가·삭제·검사는 ZIP에서만(분할 ZIP 제외), 삭제·선택 풀기는 선택이 있을 때만.
- 환경설정 탭: 일반 / 압축 풀기 / 압축하기 / 목록 / 탐색기 연동.
- "기본값으로 되돌리기", "최근 목록 지우기" 추가.
- 레지스트리(탐색기 연동)는 값이 바뀔 때만 쓰고, 실패해도 나머지 설정은 저장합니다.
- 최근 항목 경로에 `_`가 있으면 사라지던 문제 수정.
- 테스트: `tests/WangZip.App.Tests/MainWindowMenuTests.cs`, `EnglishStringsTests.cs`.

### 3-7. 테마 / 접근성

- 전역 `TextBlock` 스타일 제거 후 창·컨트롤에 테마 글자색을 지정해, 다크 테마에서 대화상자·메뉴·체크 상자 글자가 보이도록 보정했습니다.
- 진행 창·미리보기 창의 흰 배경을 테마 배경으로 교체.
- 대화상자에 `Esc`(IsCancel), 처음 포커스, `AutomationProperties.Name` 추가.
- 테스트: `tests/WangZip.App.Tests/ThemeSmokeTests.cs`.

### 3-8. 릴리스 자동화

- `.github/workflows/release.yml` 신규:
  - `v*` 태그 푸시 → Core 테스트 → 앱/CLI 게시 → 포터블 ZIP + Inno Setup 설치 프로그램 → GitHub Release 첨부.
  - `workflow_dispatch` + 버전 입력 → 산출물만 만들고 릴리스에는 첨부하지 않음.
- `.github/workflows/build.yml`에 App UI 스모크 테스트 단계 추가.

> v0.9.0에서 `v0.9.0` 태그 푸시로 `release.yml`이 실제 성공했습니다. 설치 프로그램과 포터블 ZIP이 Release에 첨부됐고, 패키지 내부 어셈블리·CLI 버전도 0.9.0으로 확인했습니다.

---

## 4. 자동 테스트가 보장하는 것 / 보장하지 않는 것

**보장함**

- ZIP/분할 ZIP/7z/TAR 생성·읽기 왕복, CRC/무결성.
- Deflate64/BZip2 읽기.
- 압축 풀기 계획(폴더 만들기/휴지통), 일시정지 게이트.
- 영어 문자열 키 중복/누락, 메뉴 구성·단축키 중복.
- WPF 창 생성과 기본 테마 색상(스모크 수준).

**보장하지 않음**

- 실제 WPF 마우스 드래그 선택·탐색기 드롭.
- 실제 탐색기 우클릭 메뉴, 업그레이드/제거.
- 일시정지·대기열의 실제 장시간 작업 동작.
- 다크/라이트 런타임 전환과 메뉴 상태별 색상.
- 4GB 초과 ZIP64 분할, 암호 걸린 분할 ZIP, 유니코드 파일명 분할.
- 7z/TAR 생성의 취소·덮어쓰기·매우 긴 경로.

---

## 5. 다음 담당자 우선순위

1. **서명된 MSIX로 Windows 11 첫 우클릭 메뉴를 검증합니다.** 신뢰된 서명 확보 후 테스트 PC에서 설치·업그레이드·제거와 단일/다중/혼합 선택 동작을 확인합니다.
2. 공개 설치본으로 드래그 연속 실행과 고전 우클릭 일괄 풀기를 확인합니다. 분할 ZIP 4GB+, 암호 걸린 분할 ZIP의 안내, 런타임 테마 전환 등은 아래 체크리스트를 따릅니다.
3. 다음 기능 후보는 셸 네임스페이스 드래그 아웃과 분할 7z/RAR입니다.
4. 릴리스 버전은 아래 파일에서 함께 올립니다.
   - `src/WangZip.App/WangZip.App.csproj` (`<Version>`)
   - `src/WangZip.Cli/WangZip.Cli.csproj` (`<Version>`)
   - `src/WangZip.Cli/Program.cs` (도움말의 `vX.Y.Z`)
   - `installer/wangzip.iss` (`MyAppVersion`)
   - `publish.ps1`, `installer/build-installer.ps1` (`$version`)
5. `README.md`와 `CHANGELOG.md`의 버전/기능 설명을 함께 갱신합니다.

---

## 6. 수동 검증 체크리스트

### A. 분할 ZIP 읽기

- [ ] 7-Zip/Info-ZIP으로 만든 `.z01 … .zip` 세트를 첫 볼륨과 마지막 `.zip` 양쪽에서 열기
- [ ] `.zip.001` / `.001 …` 바이트 분할 세트 열기
- [ ] 목록·검색·폴더 트리·미리보기 정상
- [ ] 전체 풀기 후 원본과 해시/CRC 비교
- [ ] 한글 파일명, 빈 폴더, 중첩 폴더
- [ ] 볼륨이 빠졌을 때 이해 가능한 오류
- [ ] 분할 ZIP에서 항목 추가/삭제가 비활성화되는지
- [ ] 암호 걸린 분할 ZIP의 처리(현재 미지원 안내)

### B. 분할 ZIP 만들기

- [ ] 100MB 분할 생성 후 첫 볼륨으로 열기/풀기
- [ ] 기존 파일 덮어쓰기 확인
- [ ] 취소 시 임시/분할 파일 정리
- [ ] CLI `create … --split 100M`

### C. 7z / TAR 만들기

- [ ] ZIP, 7z, TAR, TAR.GZ, TAR.BZ2 각각 생성 후 다시 열기/풀기
- [ ] 형식 전환 시 확장자 변경, ZIP 전용 옵션 비활성화
- [ ] 취소·덮어쓰기·빈 폴더·긴 경로·큰 파일
- [ ] CLI 확장자 추론(`.7z`, `.tar`, `.tar.gz`, `.tar.bz2`)
- [ ] 7z 결과를 7-Zip 등 외부 도구로 열기

### D. 일시정지 / 대기열

- [ ] 압축·풀기·검사·삭제 각각 일시정지/계속
- [ ] 일시정지 중 경과 시간 정지, 취소 즉시 동작
- [ ] 작업 2개 이상 시작 시 순차 실행과 "대기 중" 표시
- [ ] 대기 중인 작업 취소
- [ ] 진행 창을 닫았을 때 동작

### E. 메뉴 / 단축키 / 환경설정

- [ ] 모든 단축키(`Del`, `Enter`, `Ctrl+W`, `Ctrl+Shift+E`, `Ctrl+,`, `Ctrl+F`, `F5`)
- [ ] 비활성 단추의 툴팁 이유
- [ ] 환경설정 저장→재시작→복원, 기본값 되돌리기, 최근 목록 지우기
- [ ] 레지스트리 값이 바뀔 때만 쓰이는지
- [ ] 레지스트리 쓰기 실패 시 나머지 설정 저장
- [ ] 최근 항목 경로의 `_` 표시

### F. 테마 / 접근성

- [ ] Windows 라이트/다크 × 앱 시스템/라이트/다크 조합
- [ ] 파일·편집·도구·보기·도움말, 최근 항목 중첩 메뉴, 목록/폴더 트리 우클릭
- [ ] 단축키 표시, 마우스 오버, 열림, 비활성 항목
- [ ] 런타임 테마 전환
- [ ] 대화상자 `Esc`, Tab 순서, 화면 읽기 이름

### G. 드래그 앤 드롭

- [x] 파일/폴더를 함께 선택해 탐색기로 드롭, 취소 후 재시도
- [ ] 첫 복사 중 두 번째 드래그
- [ ] 준비 중 버튼을 놓거나 다시 누르기
- [x] 2GiB 초과 안내에서 선택을 유지한 채 선택 풀기 창으로 전환
- [ ] 임시 캐시 8GiB 한도, 최근 2일 보호 정책
- [ ] 앱 종료 시 임시 폴더 정리

### H. 탐색기 연동

- [ ] 압축 파일/일반 파일/폴더/폴더 배경 메뉴 구조와 중복 여부
- [ ] "이 폴더 압축" 하위 메뉴
- [ ] 메뉴 끄기, 업그레이드, 제거
- [ ] Windows 11 "더 많은 옵션 표시" 경로
- [ ] 공개 설치본의 고전 메뉴에서 다중 선택 후 ‘여기에 풀기’, 성공 확인 팝업 없이 종료
- [ ] 서명된 MSIX에서 Windows 11 첫 메뉴의 단일/다중 명령, 지원·미지원 형식 혼합 선택, 설치·업그레이드·제거

---

## 7. 릴리스 절차 (다음 릴리스 기준)

> v0.9.2는 이미 릴리스됐습니다. 아래는 다음 버전(예: `0.9.3`)의 절차입니다.

### 권장: 태그 푸시로 CI 릴리스

```powershell
# 1) 버전 상향과 README/CHANGELOG 갱신 후
.\.dotnet\dotnet.exe build WangZip.slnx -c Release
.\.dotnet\dotnet.exe test WangZip.slnx -c Release

# 2) 릴리스에 필요한 파일만 스테이징한 뒤 커밋하고 태그 푸시
git diff --cached --check
git commit -m "Release v0.9.3"
git push origin main
git tag v0.9.3
git push origin v0.9.3
```

`release.yml`이 자동으로:

1. Core 테스트 실행
2. `artifacts/WangZip-<version>-win-x64` 게시 + ZIP 생성
3. Inno Setup으로 `WangZip-<version>-setup.exe` 생성
4. GitHub Release 생성/첨부

> `release.yml`은 Core 테스트를 실행합니다. App 테스트는 태그를 푸시하기 전에 위 명령으로 확인합니다. CI 성공 후 GitHub 릴리스의 한국어 설명과 두 산출물 이름을 확인합니다.

### 수동 릴리스(참고)

```powershell
.\publish.ps1 -Zip
# → artifacts\WangZip-<version>-win-x64\ 및 .zip

# Inno Setup 6 설치 후
& "C:\Program Files (x86)\Inno Setup 6\ISCC.exe" "/DMyAppVersion=0.9.3" installer\wangzip.iss
# → artifacts\WangZip-0.9.3-setup.exe (버전 상향 후 실행)
```

- `publish.ps1`은 `-p:Version`을 넘기지 않으므로 **csproj 버전을 먼저 올려야** 합니다.
- `installer/wangzip.iss`는 `SourceDir = ..\artifacts\WangZip-<버전>-win-x64`를 사용합니다. 게시 폴더가 먼저 있어야 합니다.
- `installer/wangzip.iss`는 기본(=`/DTestBuild` 없음)일 때 `WangZip-<버전>-setup.exe`를 만듭니다.

### 별도 MSIX 빌드

- Windows SDK의 MakeAppx/SignTool과 Visual Studio C++ x64 빌드 도구가 필요합니다.
- `publish.ps1`로 만든 폴더를 `installer/build-msix.ps1 -PublishDirectory <폴더> -CertificateThumbprint <지문>`에 넘깁니다. 인증서 없이 DLL·패키지 구조만 검증하려면 `-UnsignedTest`를 사용합니다.
- 이번 테스트 MSIX는 빌드에 성공했지만 Windows가 설치를 거부했습니다(`0x80073D2B`, 서명 없는 패키지에 실행 가능한 활성화가 포함됨). 테스트 산출물을 공개 릴리스에 올리지 않습니다.
- `release.yml`이 만드는 일반 설치 EXE·포터블 ZIP에는 MSIX를 넣지 않습니다. MSIX 설치본은 새 MSIX로 업데이트합니다.

`artifacts/`의 기존 산출물과 공개 배포본을 혼동하지 마세요. 공개 버전 배포본은 GitHub 릴리스의 CI 산출물을 기준으로 합니다.

---

## 8. 코드 지도

```
src/
├── WangZip.Core/
│   ├── ArchiveService.cs        # 형식 감지, 열기 진입점
│   ├── ArchiveModels.cs         # ArchiveFormat, CreateFormat, 옵션 모델
│   ├── CreateFormats.cs         # 확장자 ↔ 형식
│   ├── ExtractionPlanner.cs     # 폴더 만들기/휴지통 계획
│   ├── ExtractionHelpers.cs     # 진행 스로틀 + PauseGate 확인
│   ├── PauseGate.cs             # 일시정지(AsyncLocal)
│   ├── Zip/
│   │   ├── ZipArchiveSource.cs  # ZIP 읽기/검사
│   │   ├── ZipVolumeSet.cs      # 분할 볼륨 탐색 + MultiVolumeStream
│   │   ├── ZipSplitter.cs       # 만들기용 바이트 분할
│   │   ├── ZipWriter.cs         # ZIP 생성 + 다른 형식 분기
│   │   ├── ZipRewriter.cs       # ZIP 항목 추가/삭제
│   │   ├── EncryptedZipWriter.cs
│   │   └── ZipStructures.cs
│   ├── SharpCompressSupport/
│   │   ├── SharpCompressSource.cs
│   │   └── SharpCompressWriter.cs  # 7z/TAR/TAR.GZ/TAR.BZ2 생성
│   ├── Safety/                  # PathGuard, CRC32, MOTW
│   └── EnglishStrings.cs        # 영어 번역(한국어 원문이 키)
├── WangZip.App/
│   ├── MainWindow.xaml(.cs)     # 메인 창, 드래그, 메뉴
│   ├── ViewModels/MainViewModel.cs
│   ├── Dialogs/                 # Create/Extract/Progress/Preferences/Preview/Password/About
 │   ├── Theme/Theme.xaml
 │   ├── ShellIntegration.cs      # 탐색기 우클릭 등록
 │   ├── ShellCommands.cs         # 우클릭 명령, 경로 수집, 일괄 풀기 및 재시도
 │   ├── Dialogs/ExtractFailuresDialog.xaml(.cs)  # 실패 목록과 재시도
│   ├── DragTempCache.cs         # 드래그 임시 추출 캐시
│   └── Settings.cs
 ├── WangZip.Cli/Program.cs
installer/
├── wangzip.iss                  # 일반 설치 프로그램, 고전 탐색기 메뉴 등록
├── build-msix.ps1               # 별도 MSIX 패키징 및 서명
└── msix/                        # Windows 11 첫 우클릭 메뉴용 COM 확장과 등록 선언
tests/
├── WangZip.Core.Tests/          # 92개
└── WangZip.App.Tests/           # 12개 (WPF 스모크/메뉴/대화상자)
```

### 빠른 명령

```powershell
.\run-app.ps1
.\run-cli.ps1 --help
.\publish.ps1 -Zip
git log --oneline -10
```

`.dotnet/dotnet.exe`가 있으면 스크립트가 자동으로 사용합니다.

---

## 9. 알려진 한계 / 주의사항

| 항목 | 상태 |
|---|---|
| PKZIP 분할 ZIP 수정 | 읽기 전용(추가/삭제 비활성) |
| 분할 ZIP 만들기 | 단순 바이트 분할(`.zip.001`). `.z01` 레이아웃 생성은 아님 |
| 암호 걸린 분할 ZIP | 미지원 |
| ZIP64 4GB+ 분할 | 미검증 |
| 분할 ZIP 유니코드 파일명 | 미검증 |
| 7z/TAR 만들기 암호화 | 미지원(ZIP 전용 옵션) |
| 7z/TAR 만들기 | 취소·덮어쓰기·긴 경로 실제 GUI 미검증 |
| 드래그 앤 드롭 | 2GiB 제한(초과 시 선택 풀기), 캐시 8GiB, 최근 2일 보호 |
| 드래그 캐시 크기 메타데이터 | 잘못된 크기 정보가 있으면 일시적으로 예약 한도 초과 가능 |
| Windows 11 첫 우클릭 메뉴 | 별도 서명된 MSIX 필요. 확장 직접 호출을 검증했고, 설치 후 실제 메뉴 노출은 미검증 |
| 다크 테마 | 런타임 전환·상태별 색상 실제 화면 검증 필요 |
| 버전 번호 | 0.9.2 (csproj·iss·publish·CLI 도움말 동기화) |
| 공개 릴리스 | v0.9.2 게시 완료 (2026-12-10) |
| README | v0.9.2 및 별도 MSIX 빌드 안내 |
| `docs/HANDOFF.md` | 2026-11-05 문서, 최신 상태 아님 |
| `artifacts/` | 이전 빌드 및 서명 없는 테스트 산출물이 있을 수 있음 |

---

## 10. 과거 기록 요약

- **v0.6.x**: 환경설정, 탐색기 메뉴, RAR/7z 비밀번호, 안전성 수정.
- **v0.7.x**: 한/영 지원, 아이콘, 압축 풀기 대화상자 정리.
- **v0.8.0**: 탐색기 "모두 풀기".
- **v0.8.1**: 드래그 앤 드롭 개선(2GB/진행 표시/자동 정리), "왕집" 서브메뉴, 배치 메시지 억제.
- **v0.8.2**: 텍스트 미리보기, 최근 파일/폴더, 테마.
- **v0.8.3**: 드래그 앤 드롭 안정화, 탐색기 메뉴, 다크 메뉴 글자색.
- **v0.9.0**: 분할 ZIP 읽기/만들기, 7z/TAR 만들기, 일시정지·대기열, 메뉴/환경설정 개편.
- **v0.9.1**: 드래그 풀기 개선과 고전 ‘여기에 풀기’ 성공 팝업 제거.
- **v0.9.2**: 드래그 풀기 재수정, 2GiB 초과 시 선택 풀기 연결, 일괄 실패 재시도와 바이트 진행률, 첫 우클릭 메뉴용 MSIX 빌드 지원.

> 이전 625줄 인수인계서(분할 ZIP 설계 초안 포함)는 git 커밋 `afd8a0d`에 남아 있습니다. 당시 문서의 분할 ZIP 설계는 **이미 구현되어 대체되었으므로** 그대로 따르지 마세요. 특히 "bit 3 = 분할 표시"라는 설명은 틀렸습니다(bit 3은 데이터 디스크립터 사용 여부).

---

## 11. 참고

- GitHub Issues: https://github.com/karanglass24-lang/WangZip/issues
- Releases: https://github.com/karanglass24-lang/WangZip/releases
- ZIP 명세: https://pkware.cachefly.net/webdocs/casestudies/APPNOTE.TXT
- SharpCompress: https://github.com/adamhathcock/sharpcompress
- 커밋 기록: `git log --oneline -20`
- 릴리스 확인: `gh release view v0.9.2 --repo karanglass24-lang/WangZip`
- CI 확인: `gh run list --repo karanglass24-lang/WangZip --limit 5`
