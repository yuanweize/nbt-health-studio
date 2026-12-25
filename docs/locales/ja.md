<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — 日本語

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio は NBT Manager 向けの独立したオープンソースアプリ（MPL-2.0）です。iDrive 画面に車両状態、計測値と推移、バッテリー、ディーゼル後処理、故障メモリーを表示します。診断は読み取り専用で、詳細画面および故障メモリーの読み取りは駐車時のみ利用できます。車両データの取得元が提供する情報だけを表示します。

日本語の UI に対応しています。本ガイドおよび日本語 UI の訳文は草案で、母語話者からの修正を歓迎します。

> インストールは自己責任で行ってください。ヘッドユニットの変更により使用不能となるおそれがあります。v0.3.0 は従来型 NBT（x86）と NBT EVO（ARMv7）向けにビルドし、シミュレーションデータを使ったデスクトップ環境で確認しています。QNX VM や実車での検証はまだ行っていません。


v0.3.0 の完全な日本語 README です。英語版・簡体字中国語版を管理上の基準とし、日本語の母語レビューを歓迎します。BMW 製品ではなく、BMW AG や NBTFoundry と提携・承認関係はありません。BMW、iDrive、NBT は BMW AG の商標です。

[ダウンロード（プレリリース）](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [言語対応表](README.md)

> v0.4.0：スポーティーな新計器と同乗者向け任意の読み取り専用開発者診断。停車時に有効化し、追加の診断要求はありません。以下の画像・動画は v0.3.0 の記録です。
> v0.4.1：各集計 CSV に最新の有効な 256 件を保持し、移行時に古い記録を削除します。画面と権限に変更はありません。
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## 動画と画面ギャラリー

実際のデスクトップアプリを録画した英語動画（2分16秒）です。模擬車両データを使用し、実車試験ではありません。以下は英語画面の実測キャプチャで、イメージ画像ではありません。中国語画面は中国語 README を参照してください。詳細画面は駐車時のみ利用できます。

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **概要と確認範囲** | **異常のある概要** |
| --- | --- |
| ![概要と確認範囲](../screens/en/overview-standard.png) | ![異常のある概要](../screens/en/overview-warning.png) |
| **バッテリーと充電** | **ディーゼル後処理** |
| ![バッテリーと充電](../screens/en/battery.png) | ![ディーゼル後処理](../screens/en/diesel.png) |
| **DPF再生中** | **システム構成** |
| ![DPF再生中](../screens/en/essential-regen.png) | ![システム構成](../screens/en/systems-standard.png) |
| **高度なディーゼル値** | **推移と参考値** |
| ![高度なディーゼル値](../screens/en/advanced-diesel-regen.png) | ![推移と参考値](../screens/en/trends.png) |
| **故障の説明** | **データ源・プロファイル** |
| ![故障の説明](../screens/en/faults-explain.png) | ![データ源・プロファイル](../screens/en/sources.png) |
| **期限切れデータ** | **走行中のロック** |
| ![期限切れデータ](../screens/en/essential-stale.png) | ![走行中のロック](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## 機能

- **概要：** 確認範囲（例：10/12）を明示し、エンジン、吸気/過給、燃料、冷却、潤滑、排気/DPF、SCR/AdBlue、電装、駆動系、シャシー、空調、車両の12系統を表示。色と形、バーで正常確認、部分確認、古いデータ、未取得、未監視、異常を区別。キーとなる値がない系統は確認済みとは表示しません。
- **基本：** レッドゾーン付き回転計、ギヤ、速度、冷却水・油温、電圧、燃料を大きく表示し、DPF再生時にマークを付けます。
- **高度：** 8値の小グラフ、セッション最小・最大、参考値。エンジン、ディーゼル、温度、電装、SCR の5グループを押して切替。
- **バッテリーと充電**（駐車時）：SOC・SOH、電流センサー実測または電圧推定の充電状態、電流、温度、オルタネーター負荷、最低電圧、10分間グラフ。
- **ディーゼル後処理**（駐車時）：DDEのDPF負荷または通常再生間隔の割合、再生履歴と根拠（カウンター・フラグ・温度推定）。取得可能ならSCR/AdBlueのレベル、航続距離、温度、圧力、NOx低減率。
- **システム：** 外気→吸気→ターボ→エンジン→排気→DPF→SCRと燃料・冷却・バッテリー・潤滑・変速機/シャシーの模式図、状態と装備根拠。実車の設計図ではありません。
- **推移とエキスパート：** 10分間のグラフ、古いデータは途切れ、参考線と5分傾向。エキスパート（駐車時）は単位、品質（実測・計算・期限切れ・利用不可・車両非対応・再生）、経過時間、正確な経路（`UDS 22 F405 · DME/DDE 12`）、統計を表示。
- **故障メモリー**（駐車時）：OBD 03/07 と7制御ユニット UDS 19 02。説明、根拠、状態、系統、点検方向を示し、部品交換を指示しません。消去機能はありません。
- **走行・履歴・整備：** 走行、セッション、再生、ユーザー自身のオイル・ブレーキ液整備目印（BMW CBS ではない）。オフライン QR、Markdown レポート、`tools/hs_report.py` でグラフ付きオフライン HTML。
- **データ源と車両プロファイル：** `auto` は推測しない、`f1x-n57`（F10/F11 N57）、`f11-n57-scr`（サービスツールでSCRを確認したF11 530d xDrive）。実車検出は根拠を追加するだけ。スマホ Companion は確認範囲、全値と品質・推移、ディーゼル、バッテリー、故障検索・説明、走行・セッション、プロファイルをローカル表示。
- UIは7言語、BMW/MINI/Supraテーマ、メートル法・ヤードポンド法、bar/kPa/psi、昼夜モード対応。

## データの取得元

- CDS `car-data`：13名称、回転数、冷却水/油温、トルク、速度、ギヤ、走行距離、パーキングブレーキ、電池、燃料/航続距離、外気温、TPMS、エンジン情報。VIN・位置なし。EVO由来の形式は従来型NBTでは未検証。
- `diag` UDS `22 F4xx` または OBD 01：負荷、過給圧 (MAP−baro)、目標値、MAF、レール圧力、燃料流量、EGT、DPF圧力/温度、電圧、MIL。ECUの対応ビットマップにある値のみ要求。
- メーカー値 `22`：DPF再生距離・入口温度、過給目標 (DDE 7.x/N57)、8HP油温。nf-gauges由来の実験的機能、拒否されたら再送しません。SCR PID `85`/`9B`：対応していればレベルの1バイトのみ。
- `files` のCSV：SCR、IBS、DPFの追加値。`examples/definitions/scr-ibs-template.csv` にプレースホルダー、識別子は所有者が確認。
- 故障: UDS `19 02 0D` / OBD `03`/`07`、DME/DDE 12、EGS 18、VTG 19、DSC 29、CAS/FEM 40、KOMBI 60、IHKA 78。駐車時のみ、BMWの非公開説明文なし。

[データの取得元](../data-catalog.md)

## 対応機種と検証状況

D = デスクトップ模擬データ、B = 実機向けビルド・SDK `check_module.py`・署名・`nbt-verify`、V = QNX VM または NBTFoundry simulator（ライセンス済みQNX SDP 6.5、simulatorはさらにx86-64 Linuxと所有するファームウェア）、C = 実車。NBTFoundryのメンテナーが、コミュニティ版 v0.4.1 の NBT、NBT EVO、EntryNav2 シミュレーターでのインストール、起動、表示、終了を確認しました（外部確認 V）。実車検証（C）は未実施です。SCR/IBS/CDSは模擬、デコーダと故障パーサはテスト済み。Companionはビルド済み、ペアリング電話実機は未確認（Manager ≥0.8.0）。診断にはbridge runner 1.26とDMEへの経路（ENET/gatewayまたはMOST）が必要。NBTでは分割画面・iDriveステータスバーはSDK非対応、Managerステータス行を使用。ローカル単体485項目、起動・ポリシー・パッケージ19件。CI設定済みだが未実行。速度不明は駐車と見なしません。

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[対応機種と検証状況](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## クイックスタート（車両不要）

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

bootstrapで固定コミットのSDK/Managerとツールチェーン、imageでmacOS/Windows用Linux Docker、testで485項目+19テスト、shotsで画面、runでX11/XQuartz、demoで英中動画を生成。矢印＝傾ける、Enter＝押す、Backspace＝BACK、Tab＝OPTION、Esc＝終了。`NBT_SETTING_SOURCE` は `demo-nodata`、`demo-stale`、`demo-cardata` も可。`demo-std` は定義ファイルなしの従来型NBT模擬環境。`demo` と `NBT_HS_REPLAY=path/to/session-0001.csv` で再生、`python3 tools/hs_report.py <folder> -o report.html` で報告生成。

## ヘッドユニットへのインストール

NBT Manager がインストール・動作済み（[手順](https://nbtfoundry.github.io/install.html)）、アプリが許可されていること。**必ず駐車してから。** 通常は電話の Apps タブからコミュニティ署名済み v0.4.1 ベータをインストールします。開発者鍵は不要です。独立した開発者版を試す場合のみ、対応パッケージ、SHA256SUMS、developer-public.pem を取得してハッシュを確認し、Car › Manage › Developer keys › Pick a key file で公開鍵を追加、車両側の同じ指紋を確認します。App Manager（NBT: MENU › Multimedia › App Manager）を開き電話から .nbt を送信、車載画面で承認します。Manager がパッケージを確認してからアプリを表示します。

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**署名チャネルを混在させないでください。** コミュニティ v0.4.1 のシーケンスは 4001、開発者版は 5 です。コミュニティ版は Apps から更新し、開発者版で上書きしないでください。アンインストールはローカルデータを消去します。ロールバックは同じ署名チャネルと Manager 0.55.0 以降を使用してください。古い Manager は旧パッケージを拒否する場合があります。

## 設定

電話のNBT Managerで設定変更。ほとんどは即時、データ源は次回起動時。`cardata` は診断要求を一切送らず、`auto` はCDSと診断を併用。走行時は要求頻度を減らします。

| 設定 | 選択肢 |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## プライバシーと安全性

データはヘッドユニットのアプリ専用フォルダ内に保存。VIN、位置、アカウント、クラウドなし。署名済みパッケージは`read`・`codes`のみ、`clear`・`control`・`drive`なし。要求は `22`、`01`、`03`、`07`、`19` のみで、テストで強制。走行時は頻度減少、別の診断機を検出すると退避。

[プライバシーと安全性](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**追加機器？** CDSは不要。ENETなしのDME応答はMOST経路次第。**車両非対応？** ECUが未対応と回答。**Expertのロック？** 走行または速度不明。**故障消去？** 不可。**ISTAや整備工場の代替？** いいえ、閾値は一般的参考で車両警告を優先。**ファーム更新？** BMW更新前にManagerを削除、更新後再インストール。

## ドキュメントと貢献

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## ライセンス

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0。NBTFoundry/templateからの部分はMPL-2.0。LVGL（MIT）、Montserrat/Noto Sans CJK（OFL-1.1）、picolibc（BSD系）、NBT App SDK（MPL-2.0）等は各ライセンスを保持します。貢献、翻訳レビューを歓迎します。

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
