<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — 繁體中文（台灣）

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · **繁體中文** · [語言支援一覽](README.md)

在 BMW iDrive 螢幕上查看車輛健康狀態、即時資料、工程參數與歷史記錄。Health Studio 是在 [NBT Manager](https://github.com/NBTFoundry/manager) 上運作的獨立開源應用程式（MPL-2.0），支援經典 NBT（iDrive 4）與 NBT EVO（iDrive 6）。僅顯示資料來源實際提供的資訊，不自行假設車輛已配備某項裝置。

> **警告：在車機上安裝軟體有可能造成車機無法使用。** 請先閱讀[風險與責任聲明](../../DISCLAIMER.md)。Health Studio 採嚴格唯讀設計，不清除故障碼、不編碼、不刷寫、不執行任何車輛動作。詳細車機診斷畫面及主動讀取故障記憶僅在駐車時開放；已啟用的副駕駛座手機頁面可在行駛中查看既有唯讀參數。速度未知絕不視為駐車。
>
> 這不是 BMW 產品，也不代表 BMW 認證。NBTFoundry 社群的簽章與目錄收錄不等於原廠驗證或實車測試。BMW、iDrive、NBT 均為 BMW AG 商標。

[下載 v0.4.1 開發者簽章預覽版](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry 社群簽章 Beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [安裝與使用指南](../user-guide.md)

## 版本與語言

- **v0.4.0：**原創運動風數位儀表，含大字體車速、精確轉速刻度、獨立檔位、異常提示、夜間亮度；新增必須於駐車時明確同意才啟用的副駕駛座開發者診斷，僅顯示既有資料，不增加診斷請求。
- **v0.4.1：**維護更新，每份歷史摘要 CSV 僅保留最近 256 筆有效且完整的記錄。正常舊檔會於升級時自動遷移，超出上限的舊記錄會移除；嚴重損壞而無法安全遷移的檔案保持原樣。介面及唯讀權限不變。[驗證證據](../evidence/release-0.4.1.md)
- **v0.5.0 候選版：**採用 NBTFoundry [SDK 0.27.0](https://github.com/NBTFoundry/sdk/releases/tag/v0.27.0)，新增捷克語、波蘭語、歐洲葡萄牙語、韓語、俄語及繁體中文，共 13 種介面語言。新增語言需要支援該語言的 NBT Manager（目前 [0.56.0 Beta](https://github.com/NBTFoundry/manager/releases/tag/v0.56.0) 或後續相容版本）。候選版尚未公開發行或經過實車驗證；語言由 Manager 傳遞，並非獨立設定。詳見[語言支援一覽](README.md)與[相容性](../compatibility.md)。

本繁體中文指南及新增 UI 翻譯為可供審閱的版本，歡迎熟悉台灣用語與 BMW 汽車維修術語的母語人士提供修正。英文及簡體中文指南是專案管理上的基準。

## 演示影片與畫面

以下使用真實桌面 SDK 應用程式的 v0.4.0 擷取畫面及模擬車輛資料，並非實車畫面或繁體中文候選版截圖。

https://github.com/user-attachments/assets/72f85e6a-ed70-4a12-94bf-d340a66a132d

[簡體中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.4.0/healthstudio-0.4.0-demo-zh.mp4) · [英文及中文媒體檔案](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871) · [較早完整影片](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4)

影片片尾的 Companion 協定回應來自真實桌面模擬，不是假造的手機 UI，也未連接配對手機或實車。

| 最新儀表（簡體中文模擬） | 駐車確認（簡體中文模擬） |
| --- | --- |
| ![儀表](../screens/v0.4.0/zh/essential-motorway.png) | ![確認](../screens/v0.4.0/zh/developer-opt-in.png) |
| **已配備 SCR 但未監測、電氣部分檢查** | **有異常的總覽** |
| ![總覽與涵蓋範圍](../screens/v0.4.0/zh/overview-standard.png) | ![異常總覽](../screens/v0.4.0/zh/overview-warning.png) |
| **電瓶與充電** | **柴油後處理** |
| ![電瓶與充電](../screens/v0.4.0/zh/battery.png) | ![柴油後處理](../screens/v0.4.0/zh/diesel.png) |
| **DPF 再生中的基本畫面** | **系統示意** |
| ![再生狀態](../screens/v0.4.0/zh/essential-regen.png) | ![系統](../screens/v0.4.0/zh/systems-standard.png) |
| **進階柴油參數** | **趨勢與參考線** |
| ![進階柴油參數](../screens/v0.4.0/zh/advanced-diesel-regen.png) | ![趨勢與參考線](../screens/v0.4.0/zh/trends.png) |
| **故障解釋** | **資料來源與車輛配備** |
| ![故障解釋](../screens/v0.4.0/zh/faults-explain.png) | ![資料來源](../screens/v0.4.0/zh/sources.png) |
| **失效資料灰色顯示** | **行駛中鎖定** |
| ![失效資料](../screens/v0.4.0/zh/essential-stale.png) | ![鎖定](../screens/v0.4.0/zh/locked-while-moving.png) |

[GL 桌面路徑](../screens/desktop-app-gl.png) · [經典 NBT CPU 畫面路徑](../screens/desktop-app-cpu-frames.png) · [v0.4.0 驗證](../evidence/hmi-developer-v0.4.0.md)

## 功能

- **總覽：**清楚說明確認範圍（例如 10/12），顯示引擎、進氣及增壓、供油、冷卻、潤滑、排氣/DPF、SCR/AdBlue、電氣、傳動、底盤、空調環境與整車等 12 個系統。以顏色與形狀區分已檢查正常、部分檢查、資料已失效、無資料、未監測及異常；缺少關鍵數值的系統不會顯示為已完整檢查。
- **基礎：**帶紅區轉速表、檔位、車速、冷卻液、機油溫度、電壓、燃油等適合日常使用的大字體數值。微粒過濾器再生時會顯示標記。
- **進階：**8 項數值附小型曲線、工作階段最低/最高值及參考標記；可按下切換引擎、柴油、熱管理、電氣與 SCR 五組資料。
- **電瓶與充電（駐車）：**電瓶荷電狀態、健康度、充放電狀態（依感測器電流實測或由電壓估算）、電流、溫度、發電機負載、最低電壓及 10 分鐘電壓曲線。
- **柴油後處理（駐車）：**DDE 提供的 DPF 負載或占平均再生間隔的比例、再生狀態、近期再生及依據（DDE 計數器、標記或溫度推估）；資料來源可用時顯示 SCR/AdBlue 液位、續航里程、溫度、壓力、NOx 降低率。
- **系統示意：**外氣 → 進氣 → 渦輪 → 引擎 → 排氣 → DPF → SCR；燃油、冷卻、電瓶、潤滑、變速箱及底盤等支路。這不是實車的 CAD 或電路圖，詳細面板會說明裝置配備的依據。
- **趨勢及專家（專家僅駐車）：**任選資料的最近 10 分鐘曲線，無新資料時斷開，以虛線顯示參考限值與 5 分鐘趨勢。專家畫面包含單位、品質（即時、計算值、已失效、不可用、本車不支援、重播）、時間、精確途徑（例如 `UDS 22 F405 · DME/DDE 12`）及統計值。
- **故障記憶（駐車）：**排放故障碼 OBD 03/07 及 7 個控制模組 UDS 19 02。顯示含義、依據、狀態、系統及建議檢查方向，不指示直接更換零件，絕不清除故障碼。
- **行程、歷史、保養：**即時行程及行程、工作階段、再生歷史資料；機油、煞車油保養標記是車主設定，並非 BMW 的 CBS 保養資料。支援離線 QR Code 摘要及 Markdown 報告；`tools/hs_report.py` 可使用應用程式資料目錄產生含圖表的離線 HTML 報告。
- **資料來源、車輛配備及手機頁面：**`auto` 不作假設、`f1x-n57`（F10/F11 N57）、`f11-n57-scr`（由診斷工具確認有 SCR 的 F11 530d xDrive）。辨識結果只能新增證據，不能擅自刪除系統。Companion 手機頁本地呈現確認範圍、即時數值及品質、趨勢、柴油、電瓶、故障解釋與搜尋、歷史、配備。
- v0.4.x 支援 7 種介面語言（英語、簡體中文、德語、法語、義大利語、西班牙語、日語），BMW/MINI/Supra 主題、公制/英制，bar/kPa/psi 與晝夜模式。v0.5.0 候選版的新增語言以 SDK 與實測結果為準。

## 資料來源

| 來源 | 途徑及說明 |
| --- | --- |
| iDrive 車輛資料（CDS） | Manager `car-data` 13 個名稱：轉速、冷卻液/機油溫度、扭力、車速、檔位、里程、駐車煞車、電瓶、燃油與續航、外氣溫、胎壓、引擎資訊。不讀取 VIN 或位置；資料格式源自 NBT EVO，仍待經典 NBT 實車測試。 |
| 引擎標準參數 | Manager `diag`，UDS `22 F4xx` 或 OBD 模式 01；負載、增壓（歧管壓力 − 大氣壓）、目標值、空氣流量、共軌壓力、燃油流量、排氣溫度、DPF 壓力/溫度、電壓及 MIL 等。只要求 ECU 支援清單中的資料。 |
| 原廠特定值 | UDS `22`：DDE 7.x/N57 的 DPF 再生里程、入口溫度、增壓目標；8HP 變速箱油溫。來自 nf-gauges 的實驗性資料，遭拒絕後不繼續要求。SCR PID `85`/`9B` 僅在支援時解碼 AdBlue 液位。 |
| 定義檔 | Manager `files`；由手機傳送 CSV，提供 SCR/IBS/DPF 其他資料。模板 `examples/definitions/scr-ibs-template.csv` 中含佔位符，識別碼必須由車主核實。 |
| 故障記憶 | UDS `19 02 0D`、OBD `03`/`07`：DME/DDE 12、EGS 18、VTG 19、DSC 29、CAS/FEM 40、KOMBI 60、IHKA 78。僅駐車可讀取；BMW 未公開的原廠故障文字不包含在內。 |

[完整資料目錄](../data-catalog.md)包含單位、參考門檻及來源。

## 支援機型與驗證狀態

D = 桌面及模擬資料；B = 車機模組編譯、SDK ABI 檢查、開發者簽章與驗證；V = 授權的 QNX VM 或 NBTFoundry 模擬器；C = 實車驗證。QNX VM 需要授權的 QNX SDP 6.5；模擬器亦需適用的 x86-64 Linux 與合法取得的車機韌體。本專案未自行進行 V 或 C 測試；[社群維護者](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804)已確認 v0.4.1 在 NBT、NBT EVO 與 EntryNav2 模擬器中的安裝、啟動、顯示與關閉，僅為外部 V 級證據，非真實 ECU 數值或實車。

| 車機 | v0.4.1 開發者簽章套件 | D | B | V（社群） / C |
| --- | --- | --- | --- | --- |
| 經典 NBT、iDrive 4、x86（`NBT_…`） | `healthstudio-0.4.1-x86.nbt` | ✅ CPU 畫面 | ✅ | V / — |
| NBT EVO、iDrive 6、ARMv7（`NBTevo_…`） | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V / — |
| EntryNav2 | 無獨立套件 | — | — | V / — |

v0.4.1 已記錄 485 項核心檢查、19 項整合測試和 11 項 ASan/UBSan 啟動測試通過；兩架構模組 ABI 1.1 及簽章檢查通過。SCR/IBS/CDS 資料仍是模擬，解碼器與故障解析器有測試。Companion 已編譯，未連接配對手機。診斷需要 Manager bridge runner 1.26 及可通達 ECU 的路徑（ENET/閘道或 MOST）。經典 NBT 的分割畫面、iDrive 狀態列並未由 SDK 提供，改用 Manager 的狀態行。

[相容性](../compatibility.md) · [驗證記錄](../evidence/) · [實車驗證計畫](../car-validation.md)

## 快速開始（桌面開發，不需要車輛）

<pre><code>git clone https://github.com/yuanweize/nbt-health-studio
cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo</code></pre>

`bootstrap` 依固定提交取得 SDK/Manager 與工具鏈；`image` 為 macOS/Windows 建立 Linux Docker 桌面環境；`test` 執行測試；`shots` 產生模擬畫面；`run` 開啟視窗（Linux X11 或 XQuartz）；`demo` 輸出演示影片至 `dist/`。各版本測試數量依其驗證記錄為準。

鍵盤：方向鍵 = 撥動、Enter = 按下、Backspace = BACK、Tab = OPTION、Esc = 結束。資料來源設定 `NBT_SETTING_SOURCE` 可設 `demo`、`demo-parked`、`demo-std`（經典 NBT 無定義檔時的模擬情境）、`demo-warning`，另有 `demo-nodata`、`demo-stale`、`demo-cardata` 供測試。
重播：`demo` 與 `NBT_HS_REPLAY=path/to/session-0001.csv`；離線報告：`python3 tools/hs_report.py <folder> -o report.html`。

## 車機安裝、移除與回退

需要事先安裝且能正常運作的 [NBT Manager](https://nbtfoundry.github.io/install.html)，且車機設定已允許應用程式。**務必先駐車。**

1. 一般使用者建議從 NBT Manager 手機程式的 Apps 選擇 [社群簽章 Beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1)，不需要自行匯入開發者金鑰。若測試獨立 [開發者簽章 v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1)，需下載正確架構套件、`SHA256SUMS` 與 `developer-public.pem`。
2. 獨立開發者版先核對 SHA256，再匯入開發者公鑰：手機 Manager 的 Car › Manage › Developer keys › Pick a key file，並在車機上確認指紋。自行開發者可使用 `tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem`；私鑰應置於倉庫以外，勿分享。
3. 車機開啟 App Manager（NBT：MENU › Multimedia › App Manager），由已配對的 Manager 手機程式傳送所需 `.nbt`，在車機畫面上確認安裝。
4. Manager 執行無介面的健康檢查，成功後才列出應用程式。

<pre><code>shasum -a 256 -c SHA256SUMS --ignore-missing</code></pre>

**簽章來源不可混用。**社群 v0.4.1 套件序號 4001（前版 4000），開發者 v0.4.1 序號 5；開發者套件不是社群套件的直接升級路徑。已安裝社群套件請透過 Apps 更新，不應為升級而卸載。

移除會刪除車機上本應用程式的歷史、行程、保養標記及報告。回退時保持原簽章來源，開發者套件舊版請參閱 [v0.3.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.3.0)。Manager 0.55.0 起可在支援的退版流程中安裝較舊套件；更早版本可能拒絕舊版，若先移除會失去資料。未發布的 v0.5.0 不應視為可安裝的正式升級。繁體中文等 6 個新語言需等 v0.5.0 相容套件與 Manager 0.56.0 或後續相容版。

Health Studio 本身不安裝額外服務、不修改編碼、不新增自動啟動項目，安裝由 Manager 負責。

## 設定

在手機 NBT Manager 中修改，通常即時生效，資料來源於下次啟動時生效。UI 語言由 Manager 選擇，新語言的載入依 SDK 支援而定。

| 設定 | 選項 |
| --- | --- |
| 資料來源 | `auto`（iDrive 資料及診斷）、`cardata`（不送出診斷請求）、`demo`、`demo-parked`、`demo-std`、`demo-warning` |
| 車輛配備 | `auto`（不作假設）、`f1x-n57`、`f11-n57-scr` |
| 單位 / 增壓單位 | 公制 / 英制；bar/kPa/psi |
| 啟動畫面 / 進階組 | overview/essential/advanced；engine/diesel/thermal/electrical/scr |
| 顯示 | auto/day/night |
| 診斷要求速率 | gentle（2/s，行駛時 1/s）；normal（4/s，行駛時 2/s） |
| 自訂 | 機油保養間隔、歷史記錄、原廠特定值、除錯日誌 |

## 隱私與安全

資料只存於車機本應用程式的私有目錄，不讀取 VIN 或位置、不建立帳戶、不上傳雲端。簽章套件只向 NBT Manager 申請 `read` 及 `codes`，沒有 `clear`、`control` 或 `drive`。原始碼只構造 `22`、`01`、`03`、`07`、`19` 請求；政策測試強制檢查。行車時降低請求頻率，偵測其他診斷設備連線時主動退讓。詳見 [安全](../safety.md)、[隱私](../privacy.md)及[風險與責任聲明](../../DISCLAIMER.md)。

## 常見問題

**需要額外硬體嗎？** iDrive CDS 本身不需要；無 ENET 時，引擎控制模組能否透過 MOST 回應取決於車輛。

**為什麼部分資料顯示「本車不支援」？** ECU 回報沒有該數值，Health Studio 不自行填造。

**為什麼專家畫面被鎖定？** 車輛行駛中或車速未知；詳細畫面僅駐車開放。

**能清除故障碼或代替 ISTA 嗎？** 不能。所有參考門檻僅為一般參考，不是 BMW 技術規範；請重視車輛自身警示，必要時請專業技師確認。

**升級 BMW 韌體會影響嗎？** 依 NBT Manager 的官方建議，先移除 Manager、完成韌體更新，再重新安裝。

**為什麼手機語言已切換但 Health Studio 還是舊語言？** v0.4.x 尚未包含六個新語言。等待支援它們的正式候選版驗證及發布，並核對 Manager 版本。

## 文件與貢獻

[架構](../architecture.md) · [架構決策記錄](../adr/) · [資料目錄](../data-catalog.md) · [相容性](../compatibility.md) · [實車驗證](../car-validation.md) · [開發](../development.md) · [發布](../release.md) · [社群目錄提交](../community-submission.md) · [工程日誌](../engineering-log.md) · [Agent 指南](../agent-guide.md) · [使用指南](../user-guide.md)

[更新日誌](../../CHANGELOG.md) · [路線圖](../../ROADMAP.md) · [貢獻指南](../../CONTRIBUTING.md) · [安全](../../SECURITY.md) · [致謝](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## 授權

Copyright (c) 2026 NBT Health Studio contributors。依 Mozilla Public License 2.0 授權。部分內容改編自 [NBTFoundry/template](https://github.com/NBTFoundry/template)（MPL-2.0）。第三方元件保留各自授權：LVGL（MIT）、Montserrat 與 Noto Sans CJK（OFL-1.1）、picolibc（BSD 類）、NBT App SDK（MPL-2.0）等。歡迎提交翻譯審閱及具有可重現證據的問題回報。

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
