<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — 한국어

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio는 NBT Manager용 독립 오픈소스 애플리케이션(MPL-2.0)입니다. iDrive 화면에 차량 상태, 측정값 및 추세, 배터리, 디젤 배기가스 후처리와 고장 기록을 표시합니다. 진단은 읽기 전용이며, 상세 화면과 고장 기록 읽기는 주차 상태에서만 사용할 수 있습니다. 차량 데이터 소스에서 실제 제공하는 값만 표시합니다.

이 문서는 한국어입니다. 아직 출시되지 않은 0.5.0 후보 버전은 NBT Manager 0.56.0 이상에서 한국어 UI를 제공하며, 출시된 0.4.x는 7개 언어를 지원합니다.

> 설치는 사용자 책임입니다. 헤드 유닛 변경으로 제품을 사용할 수 없게 될 수 있습니다. v0.3.0은 기존 NBT(x86)와 NBT EVO(ARMv7)용으로 빌드되었으며 시뮬레이션 데이터를 사용한 데스크톱에서 검증했습니다. QNX 가상 머신이나 실제 차량에서는 아직 테스트하지 않았습니다.


v0.3.0의 전체 한국어 README 번역입니다. **출시된 v0.4.x에는 한국어 UI가 없으며 v0.5.0 후보에 있습니다.** 지원 언어는 언어 표를 참고하세요. 영어 및 중국어 간체 README가 유지 관리 기준이며 모국어 검토를 환영합니다. BMW 제품이 아니며 BMW AG나 NBTFoundry와 제휴 또는 승인 관계가 없습니다. BMW, iDrive, NBT는 BMW AG의 상표입니다.

[다운로드 (프리릴리스)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [언어 지원표](README.md)

> v0.4.0: 스포츠 계기판과 동승자용 선택적 읽기 전용 개발자 진단. 정차 중 활성화하며 추가 진단 요청은 없습니다. 아래 갤러리와 비디오는 v0.3.0입니다.
> v0.4.1: 각 요약 CSV의 최근 유효한 256개 기록을 유지하며 마이그레이션 시 이전 기록은 삭제됩니다. UI와 권한은 변경되지 않습니다.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## 영상 및 화면 갤러리

실제 데스크톱 애플리케이션의 영문 녹화 영상(2분 16초)입니다. 시뮬레이션 데이터를 사용했으며 실차 시험이 아닙니다. 아래는 실제 영어 UI 캡처이며 목업이 아닙니다. 중국어 화면은 중국어 README를 참고하세요. 상세 진단 화면은 주차 시에만 이용 가능합니다.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **종합 상태 및 확인 범위** | **이상 소견이 있는 상태** |
| --- | --- |
| ![종합 상태 및 확인 범위](../screens/en/overview-standard.png) | ![이상 소견이 있는 상태](../screens/en/overview-warning.png) |
| **배터리 및 충전** | **디젤 후처리** |
| ![배터리 및 충전](../screens/en/battery.png) | ![디젤 후처리](../screens/en/diesel.png) |
| **DPF 재생 중** | **시스템** |
| ![DPF 재생 중](../screens/en/essential-regen.png) | ![시스템](../screens/en/systems-standard.png) |
| **고급 디젤 파라미터** | **추세 및 참고치** |
| ![고급 디젤 파라미터](../screens/en/advanced-diesel-regen.png) | ![추세 및 참고치](../screens/en/trends.png) |
| **고장 설명** | **데이터 소스 및 프로필** |
| ![고장 설명](../screens/en/faults-explain.png) | ![데이터 소스 및 프로필](../screens/en/sources.png) |
| **오래된 데이터** | **주행 중 잠금** |
| ![오래된 데이터](../screens/en/essential-stale.png) | ![주행 중 잠금](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## 기능

- **개요:** 확인 범위(예: 10/12)를 명시한 상태 판정과 12개 시스템(엔진, 흡기/과급, 연료, 냉각, 윤활, 배기/DPF, SCR/AdBlue, 전기, 구동계, 섀시, 공조, 차량). 색과 모양, 범위 막대로 정상 확인/일부 확인/오래됨/데이터 없음/미감시/이상 상태를 구분합니다. 주요 값이 없으면 확인 완료로 표시하지 않습니다.
- **기본:** 적색 구간 회전계, 기어, 속도, 냉각수/오일 온도, 전압, 연료를 크게 표시하고 DPF 재생 시 배지를 표시합니다.
- **고급:** 8개 값과 작은 그래프, 세션 최소/최대값과 참고치; 엔진, 디젤, 열 관리, 전기, SCR 5개 그룹을 눌러 전환합니다.
- **배터리 및 충전**(주차): 충전 및 건강 상태, 전류 센서의 충전 실측 또는 전압 기반 추정, 전류, 온도, 발전기 부하, 최소 전압, 10분 그래프.
- **디젤 후처리**(주차): DDE DPF 부하 또는 통상 재생간격 비율, 재생 상태 및 이력 근거(카운터, 플래그, 온도 추정), 제공되는 SCR/AdBlue 레벨, 주행가능 거리, 온도, 압력, NOx 저감율.
- **시스템:** 외기→흡기→터보→엔진→배기→DPF→SCR 흐름과 연료, 냉각, 배터리, 오일, 변속기/섀시 구성의 상태 및 장착 근거. 실제 차량의 설계도는 아닙니다.
- **추세 및 전문가:** 10분 추세, 새 데이터가 없을 때 간격 표시, 점선 참고 한계, 5분 추세. 전문가(주차)는 단위, 품질(실시간/계산/오래됨/사용 불가/지원되지 않음/재생), 나이, 정확한 소스 경로(`UDS 22 F405 · DME/DDE 12`) 및 통계를 표시.
- **고장 메모리**(주차): OBD 03/07 및 7개 ECU의 UDS 19 02, 의미/근거, 상태, 관련 계통과 확인 방향. 부품 교체를 지시하지 않으며 절대 고장을 삭제하지 않습니다.
- **주행·기록·정비:** 주행, 세션, 재생 기록, 개인 오일 및 브레이크액 알림(BMW CBS 아님). 오프라인 QR, Markdown 보고서, `tools/hs_report.py`로 오프라인 HTML 차트 보고서 생성.
- **데이터 소스와 프로필:** `auto` 추정 없음, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (정비 도구에서 SCR 확인된 F11 530d xDrive). 차량 탐색 결과는 근거만 추가. 스마트폰 Companion의 범위, 값과 품질/추세, 디젤, 배터리, 고장 기록/설명/검색, 주행, 세션, 프로필은 로컬에서 이용.
- UI 7개 언어, BMW/MINI/Supra 테마, 미터법/영국식 단위, bar/kPa/psi, 주야 모드.

## 데이터 소스

- CDS `car-data`: 13개 이름, rpm, 냉각수/오일 온도, 토크, 속도, 기어, 주행 거리계, 주차 브레이크, 배터리, 연료/거리, 외기온, TPMS, 엔진 정보. VIN·위치 없음. EVO 기반 형식은 클래식 NBT에서 미검증.
- `diag` UDS `22 F4xx` 또는 OBD 01: 부하, 과급압(MAP−baro), 목표, MAF, 레일 압력, 연료 유량, EGT, DPF 압력/온도, 전압, MIL. ECU 지원 비트맵에 포함된 값만 요청.
- 제조사 `22`: DPF 재생 거리 및 입구 온도, 과급 목표(DDE 7.x/N57), 8HP 오일 온도. nf-gauges에 기록된 실험 기능: 한 번 요청하고 거부되면 중단. SCR PID `85`/`9B`: 지원 시 레벨 바이트만 해석.
- CSV `files`: 추가 SCR, IBS, DPF 파라미터. `examples/definitions/scr-ibs-template.csv`는 자리표시자를 포함하며 식별자는 소유자가 확인해야 합니다.
- 고장 메모리 UDS `19 02 0D`, OBD `03`/`07`: DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. 주차 시만, BMW 비공개 문구 불포함.

[데이터 소스](../data-catalog.md)

## 호환성 및 검증

D = 데스크톱 시뮬레이션, B = 대상 빌드·SDK `check_module.py`·서명·`nbt-verify`, V = QNX VM/NBTFoundry simulator (정품 라이선스 QNX SDP 6.5 필요, simulator는 또한 x86-64 Linux PC와 소유한 펌웨어 필요), C = 실차. NBTFoundry 유지관리자가 커뮤니티 v0.4.1의 설치, 시작, 화면 표시 및 종료를 NBT, NBT EVO, EntryNav2 시뮬레이터에서 확인했습니다(외부 확인 V). 실차 검증(C)은 아직 하지 않았습니다. SCR/IBS/CDS 시뮬레이션, 디코더 및 고장 파서 단위검증. Companion 빌드 완료, 페어링 전화 미검증(Manager ≥0.8.0). 진단에는 bridge runner 1.26 및 DME에 연결되는 ENET/gateway 또는 MOST 경로가 필요. NBT SDK는 분할 화면/iDrive 상태 표시줄을 제공하지 않아 Manager 상태줄 사용. 로컬 단위 485항목, 시작/정책/패키지 19개 테스트, CI 구성됐으나 미실행. 속도 미확인은 주차로 간주하지 않습니다.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[호환성 및 검증](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## 빠른 시작 (차량 없이 PC에서)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

bootstrap으로 고정된 SDK/Manager 커밋 및 툴체인, image로 macOS/Windows Linux Docker, test로 485검사+19테스트, shots로 화면 캡처, run으로 X11/XQuartz 창, demo로 EN/ZH 영상 생성. 방향키=틸트, Enter=누름, Backspace=BACK, Tab=OPTION, Esc=종료. `NBT_SETTING_SOURCE`는 `demo-nodata`, `demo-stale`, `demo-cardata`도 지원; `demo-std`는 정의 파일 없는 클래식 NBT 모의 데이터. `demo`에 `NBT_HS_REPLAY=path/to/session-0001.csv`로 재생, `python3 tools/hs_report.py <folder> -o report.html`로 보고서 생성.

## 헤드 유닛 설치

NBT Manager 설치 및 작동 상태([설치 가이드](https://nbtfoundry.github.io/install.html)), 앱 사용 허용 필요. **주차 후에만 설치하세요.** 일반 사용자는 휴대전화의 Apps 탭에서 커뮤니티 서명 v0.4.1 베타를 설치하며 개발자 키가 필요하지 않습니다. 독립 개발자 빌드를 테스트할 때만 해당 패키지와 SHA256SUMS, developer-public.pem을 다운로드하고 해시를 확인한 후 Car › Manage › Developer keys › Pick a key file에서 공개 키를 추가하고 차량에서 동일한 지문을 확인하세요. App Manager (NBT: MENU › Multimedia › App Manager)에서 전화의 .nbt를 전송하고 설치를 승인하세요. Manager가 패키지를 확인한 후 앱을 표시합니다.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**서명 채널을 혼용하지 마세요.** 커뮤니티 v0.4.1의 시퀀스는 4001, 개발자 빌드는 5입니다. 커뮤니티 버전은 Apps에서 업데이트하고 개발자 패키지로 업데이트하지 마세요. 제거하면 로컬 데이터가 삭제됩니다. 롤백은 같은 서명 채널과 Manager 0.55.0 이상을 사용하세요. 이전 Manager는 오래된 패키지를 거부할 수 있습니다.

## 설정

휴대전화 NBT Manager에서 변경. 대부분 즉시 적용, 데이터 소스는 다음 시작 시 적용. `cardata`는 진단을 전혀 보내지 않으며 `auto`는 CDS 및 진단을 사용. 주행 시 요청 빈도는 낮아집니다.

| 설정 | 선택 사항 |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## 개인정보 및 안전

헤드 유닛의 앱 전용 폴더에만 저장, VIN·위치·계정·클라우드 없음. `read`와 `codes`만, `clear`, `control`, `drive`는 불가. 요청 `22`, `01`, `03`, `07`, `19`만 사용하며 테스트로 제한을 강제합니다. 이동 시 낮은 빈도, 다른 테스터 접속 시 양보.

[개인정보 및 안전](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**추가 하드웨어?** CDS는 필요 없음; ENET 없이 DME가 응답하는지는 MOST 경로에 달려 있음. **차량 미지원?** ECU가 해당 값을 제공하지 않는다고 응답. **전문가 모드 잠금?** 주행 중 또는 속도 미확인. **고장 삭제?** 불가. **ISTA/정비소 대체?** 불가, 일반적인 참고치이며 차량 경고 우선. **펌웨어 업데이트?** BMW 업데이트 전에 Manager 제거, 이후 재설치.

## 문서 및 기여

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## 라이선스

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. NBTFoundry/template의 일부 MPL-2.0, LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 등은 개별 라이선스를 유지합니다. 기여와 번역 검토를 환영합니다.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
