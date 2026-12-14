# HangulDash v1.0.3 (한국어 모드)

Geometry Dash 2.2081 / Geode SDK 5.11.2 / Windows x64 / Android ARM64·ARMv7를 대상으로 하는 한국어 UI 모드 소스입니다.

## Android 설치 (테스트 빌드)
- Geometry Dash 2.2081 및 호환되는 Android용 Geode(5.11.2)가 필요합니다.
- GitHub Actions의 성공한 `Build HangulDash` 실행에서 `HangulDash-multiplatform` 아티팩트를 내려받고 ZIP을 풀어 `xkdnfh.hanguldash.geode`를 가져옵니다.
- Geode의 모드 관리 화면에서 로컬 파일 가져오기 기능 또는 Geode 모드 폴더를 사용해 설치합니다. 다른 버전의 HangulDash는 먼저 제거하세요.
- Android 빌드와 실제 기기에서의 표시·터치 동작은 별도 검증이 필요합니다. iOS는 이번 버전의 지원 대상이 아닙니다.

## Windows 설치 및 빌드
1. ZIP 압축을 풉니다. 경로 문제를 피하려면 가능한 한 영문 경로(예: `C:\GDMods\HangulDash_v1.0.1_source`)를 사용하세요.
2. 압축을 푼 폴더에서 PowerShell을 열고 `geode build`를 실행합니다. Geode SDK 환경 변수와 CLI, C++ 컴파일러, CMake가 설정되어 있어야 합니다.
3. 성공하면 `build\xkdnfh.hanguldash.geode`를 확인하세요. 실제 빌드에서 표시된 파일 위치를 우선합니다.
4. 게임을 완전히 종료한 뒤 `.geode` 파일을 GD 설치 폴더 아래의 `geode\mods`에 복사하세요. Geode의 mods 폴더 열기 기능도 사용할 수 있습니다.
5. 게임을 열어 Geode 목록에서 HangulDash를 확인하고 메뉴 및 설정, 일시정지 화면을 확인하세요.

## 번역 범위
- 메뉴의 특정 기본 영어 문자열을 123개 항목의 사전과 대조합니다. 실제 표시되는 문구만 번역됩니다.
- 메인 화면 및 일시정지의 주요 이미지 버튼은 Node IDs가 일치하면 한국어 보조 라벨을 붙입니다. 원본 아이콘과 동작을 유지합니다.
- Noto Sans CJK KR Bold의 문자 서브셋을 포함합니다. Geode CLI가 빌드 시 비트맵 폰트로 변환합니다.
- 자동 번역 API, 온라인 통신, 게임 데이터 파일 변경 기능은 없습니다.
- 창작 레벨 내부 텍스트나 편집기 객체는 순회하지 않습니다. 레벨명 등의 ID가 지정된 노드는 제외합니다.
- 이미지에 직접 포함된 글자, 미등록 문자열, 여러 창의 상세 설명, 일부 게임 종료 화면 등은 영어로 남을 수 있습니다. 사전에 있어도 대상 화면/글꼴에 해당하지 않으면 번역되지 않습니다.
- 다른 모드가 레이아웃을 바꾸면 캡션 위치가 달라질 수 있습니다.

## 문제 발생 시
빌드 설정 오류가 반복되면 CMake 오류 위쪽의 Geode CLI 오류 메시지를 확인해주세요. v1.0.1은 NodeIDs 다운로드 의존성을 제거했습니다. 기존 빌드 폴더를 재사용하지 말고 새 폴더에서 빌드하세요.

이 환경에서는 Android 실기기 및 Windows 인게임 테스트를 하지 못했습니다. 소스, 폰트 문자 범위 및 설정 파일을 검증한 초기 버전입니다. 빌드 오류가 있으면 PowerShell 오류 내용을 공유하세요. 게임 실행 문제가 있으면 게임을 종료하고 `geode\mods\xkdnfh.hanguldash.geode`만 제거한 뒤 다시 실행하세요.

## 소스 수정
- `src/translations.inc`: 영어 -> 한국어 대응표
- `src/main.cpp`: 화면 탐색 및 캡션, 글꼴 교체
- `mod.json`: 모드 정보 및 비트맵 폰트에 포함할 Unicode 코드포인트
- `resources/Hangul.otf`: 한글/영문 문자 서브셋. 새로운 한글 문구를 추가할 때는 새 글리프도 포함시켜야 합니다.
- `resources/FONT-LICENSE.txt`: Noto Sans CJK 원본 및 라이선스 안내

Geode node-ids가 설치되어 있으면 이미지 버튼에 보조 라벨도 표시됩니다. 설치되지 않아도 기본 텍스트 번역은 작동하도록 외부 의존성을 제거했습니다. 모드 제거만으로 원래 UI로 복귀합니다.
