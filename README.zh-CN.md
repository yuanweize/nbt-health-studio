<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="release/icon.png" alt="" width="96"></p>

<h1 align="center">NBT Health Studio 车辆健康工作室</h1>

<p align="center">
  <b>在宝马 iDrive 屏幕上查看车辆健康、实时数据、工程细节与历史记录。</b><br>
  运行于 <a href="https://github.com/NBTFoundry/manager">NBT Manager</a> 的开源应用，支持经典 NBT（iDrive 4）与 NBT EVO（iDrive 6）。
</p>

<p align="center">
  <a href="README.md">English</a> · <b>简体中文</b> · <a href="docs/locales/de.md">Deutsch</a> · <a href="docs/locales/fr.md">Français</a> · <a href="docs/locales/it.md">Italiano</a> · <a href="docs/locales/es.md">Español</a> · <a href="docs/locales/ja.md">日本語</a> · <a href="docs/locales/cs.md">Čeština</a> · <a href="docs/locales/pt.md">Português</a> · <a href="docs/locales/ko.md">한국어</a> · <a href="docs/locales/pl.md">Polski</a> · <a href="docs/locales/ru.md">Русский</a> · <a href="docs/locales/zh-TW.md">繁體中文</a>
</p>

[语言覆盖：应用界面与文档的区别](docs/locales/README.md)

<p align="center">
  <a href="https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1"><b>社区签名 0.4.1 Beta</b></a> · <a href="https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1">开发者预发布版</a> ·
  <a href="#演示视频">演示视频</a> ·
  <a href="docs/user-guide.md">使用指南（英文）</a>
</p>

> **警告：在车机上安装软件可能导致车机损坏（变砖）。** 请先阅读[风险与责任声明](DISCLAIMER.md)。
> Health Studio 在设计上**严格只读**：从不清除故障码，从不编码、刷写或执行任何动作。车机详细视图与主动读取故障**仅在驻车时可用**；已启用的副驾驶手机页可在行驶中查看已有只读参数。
> 本项目为独立开发，并非宝马产品。NBTFoundry 社区已签名发布 0.4.1 Beta，但不代表宝马认证或实车验证。BMW、iDrive、NBT 为 BMW AG 的商标。

<p align="center">
  <img src="docs/screens/v0.4.0/zh/overview.png" alt="总览：一眼看清所有系统健康状态" width="720">
</p>

## 演示视频

**v0.4.0 · 真实桌面 SDK 录屏 · 模拟车辆数据 · 22 秒 · 无声**

https://github.com/user-attachments/assets/72f85e6a-ed70-4a12-94bf-d340a66a132d

演示新版仪表及实际驻车启用确认。片尾证据卡来自真实桌面模拟的 Companion 协议响应，**不是**假造的手机界面，也不是实车验证。

[下载 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.4.0/healthstudio-0.4.0-demo-zh.mp4) · [English demo](README.md#demo-video) · [双语媒体档案](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871) · [较早 v0.3.0 完整视频](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4)

## v0.4.1 维护更新

三个历史摘要 CSV 各保留最近 256 条有效完整记录，升级时正常旧文件会自动迁移，旧记录将移除。严重损坏而无法安全迁移的文件保留原样。界面及只读权限不变。参阅[发布验证证据](docs/evidence/release-0.4.1.md)和[社区发布](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1)。

## v0.4.0 新功能

原创运动风数字仪表：大字车速、精确转速刻度、独立挡位、清晰异常和夜间亮度。开发者诊断默认为关闭，驻车时明确同意才启用；已启用时副驾驶可在配对的 Manager 手机页按 12 个系统分类查看已有只读参数、单位、数据质量及来源，不增加诊断请求。车机复杂页面和主动读取故障的驻车门禁不变，不包含独立手机后台服务。

| 最新仪表（模拟） | 驻车确认（模拟） |
| --- | --- |
| ![新仪表](docs/screens/v0.4.0/zh/essential-motorway.png) | ![确认](docs/screens/v0.4.0/zh/developer-opt-in.png) |

[夜间仪表](docs/screens/v0.4.0/night-en/essential-motorway.png) · [验证记录](docs/evidence/hmi-developer-v0.4.0.md)

## 界面展示

以下为 v0.4.0 应用自身绘制的中文界面（`make shots`，模拟车辆数据，均带“演示”标记），非概念效果图。点击任意图片可放大，详细诊断界面仅在驻车状态下开放。

| 总览：已装备 SCR 但未监测、电气部分检查 | 有异常时的总览 |
| --- | --- |
| ![总览与覆盖率](docs/screens/v0.4.0/zh/overview-standard.png) | ![带异常的总览](docs/screens/v0.4.0/zh/overview-warning.png) |
| **电池与充电** | **柴油后处理** |
| ![电池与充电](docs/screens/v0.4.0/zh/battery.png) | ![柴油后处理](docs/screens/v0.4.0/zh/diesel.png) |
| **再生中的基础视图** | **系统** |
| ![再生状态](docs/screens/v0.4.0/zh/essential-regen.png) | ![系统示意](docs/screens/v0.4.0/zh/systems-standard.png) |
| **进阶：柴油组** | **带参考线的趋势** |
| ![进阶柴油参数](docs/screens/v0.4.0/zh/advanced-diesel-regen.png) | ![趋势与参考线](docs/screens/v0.4.0/zh/trends.png) |
| **故障解释** | **数据来源与车辆配置** |
| ![故障解释](docs/screens/v0.4.0/zh/faults-explain.png) | ![数据来源](docs/screens/v0.4.0/zh/sources.png) |
| **过期数据灰显并标注** | **行驶中锁定** |
| ![过期数值](docs/screens/v0.4.0/zh/essential-stale.png) | ![行驶锁定](docs/screens/v0.4.0/zh/locked-while-moving.png) |

真实桌面窗口：[GL 路径](docs/screens/desktop-app-gl.png) · [经典 NBT CPU 帧路径](docs/screens/desktop-app-cpu-frames.png)。视频通过 iDrive 旋钮控制套接字操作（`tools/dev.sh demo`），展示高速行驶、DPF 再生和驻车后的详细视图。**未在实车或 QNX 虚拟机验证。**

## 这是什么

Health Studio 把 iDrive 屏幕变成一个克制、清晰的车辆健康控制台：

- **总览**：总体结论会**说明检查覆盖范围**（如“已检查部分无异常 · 10/12”），并列出十二个系统（发动机、进气与增压、供油、冷却、润滑、排气与 DPF、SCR / AdBlue、电气、传动、底盘、空调环境、整车）。每个磁贴以颜色**和**形状区分“检查正常”“部分检查”“已过期”“无数据”“未监测”或异常，并带覆盖率条：关键数值缺失的系统绝不会显示为已全面检查。
- **基础**：适合日常驾驶的大字号数值：带红区的转速表、挡位与车速、冷却液、机油、电压、燃油；颗粒过滤器再生时显示提示标签。
- **进阶**：八项数值，带迷你曲线、本次最低/最高值和参考标记；发动机、柴油、热管理、电气、SCR 五组，按下切换。
- **电池与充电**（驻车）：荷电状态与健康度、充电状态（由蓄电池传感器电流**实测**，或由电压**估算**）、电流、温度、发电机负荷、本次最低电压，以及带参考区间的 10 分钟电压曲线。
- **柴油后处理**（驻车）：颗粒过滤器负载（DDE 自身数值，或占平均再生间隔的比例）、再生状态、最近几次再生及其依据（DDE 计数器、DDE 标志或温度估算），以及在有数据源时显示 SCR / AdBlue 液位、续航、温度、压力和 NOx 降低率。
- **系统**：气流示意图（外部空气 → 进气 → 涡轮 → 发动机 → 排气 → DPF → SCR；燃油、冷却、蓄电池、机油、变速箱 → 底盘），每个部件显示状态，详情面板说明装备依据。这是示意图，不是您车辆的图纸。
- **趋势**：任意数值最近 10 分钟的曲线；无新鲜数据时断开；参考限值以虚线显示；显示最近 5 分钟趋势。
- **专家**（驻车）：每项数值的单位、质量（实时 / 计算值 / 已过期 / 不可用 / 本车不支持 / 回放）、时长、精确来源路径（如 `UDS 22 F405 · DME/DDE 12`）、本次统计与参考值。
- **故障存储**（驻车）：排放故障码（OBD 03/07）及七个控制单元的故障存储（UDS 19 02），每条都有**解释**：含义及其依据、状态说明、涉及系统和建议核对方向，绝不直接给出“更换某零件”。**从不清除。**
- **行程、历史与保养**：当前行程、行程记录、会话记录与再生记录；机油保养与制动液提醒。它们是**车主自己的标记**，绝不冒充宝马的 CBS 保养数据（车机不向应用提供该数据）。
- **分享报告**：纯文本摘要以离线**二维码**显示，并可在车机上保存 Markdown 报告；`tools/hs_report.py` 可把应用数据文件夹转换成带图表的离线 HTML 报告。
- **数据来源**：车辆配置、各系统装备依据、车辆授权与应答情况、诊断路径和请求速率。
- **车辆配置**：`auto` 不做任何假设；`f1x-n57`（F10/F11 N57）；`f11-n57-scr`（诊断仪控制单元列表中含 SCR 的 F11 530d xDrive）。实车读取只会增加证据，不会删去系统。
- **手机页面**（NBT Manager Companion）：覆盖率、所有数值及其质量与趋势、柴油、电池、带解释与搜索的故障存储、行程与会话、车辆配置。全程本地。

支持七种语言（English、简体中文、Deutsch、Français、Italiano、Español、日本語），沿用 NBT Manager 的 BMW、MINI、Supra 主题，支持公制/英制、bar/kPa/psi、昼/夜模式。

**尚未发布的 v0.5.0 候选版：**固定 SDK 0.27.0 与 Manager 0.56.0 Beta，加入捷克语、波兰语、欧洲葡萄牙语、俄语、韩语及繁体中文（台湾），共 13 种应用界面语言。新增六语要求 Manager 0.56.0 或更新版本，随 Manager 语言选择，未识别语言回退英语。已发布的 v0.4.x 保持七语。[语言覆盖与验证](docs/locales/README.md)。 候选版同时将运动风格仪表界面优化为更现代的扁平设计。[真实对比](docs/screens/v0.5.0-candidate/before-after-en.png)。

## 数据从哪里来

| 来源 | 途径 | 内容 | 说明 |
| --- | --- | --- | --- |
| iDrive 车辆数据（CDS） | NBT Manager 能力 `car-data` | 转速、冷却液与机油温度、扭矩、车速、挡位、总里程、驻车制动、蓄电池电量、油量与续航、车外温度、胎压状态、发动机信息 | 共 13 项，不读取 VIN，不读取位置。格式来自 NBT EVO 固件；在经典 NBT 上**尚未验证**。 |
| 发动机控制单元标准值 | NBT Manager 能力 `diag`，UDS `22 F4xx` 或 OBD 模式 01 | 负荷、增压（歧管压力 − 大气压）、目标增压、空气流量、共轨压力、燃油流量、排气温度、DPF 压力与温度、供电电压、故障灯与故障码数量等 | **能力发现**：只请求发动机控制单元支持位图中列出的项目。 |
| 发动机控制单元厂商值 | 同上，`22` | DPF 距上次再生里程、再生平均间隔、DPF 入口温度、目标增压（DDE 7.x，含 N57）；8HP 变速箱油温 | 上游（nf-gauges）有记录；属于**实验性**：只尝试一次，控制单元拒绝后永久不再请求。 |
| 发动机控制单元，SCR 标准值 | 同上，PID `85` / `9B` | AdBlue 液位 | 仅当支持位图列出时读取（欧洲车型少见）；只解码液位字节。 |
| 定义文件 | NBT Manager 能力 `files`（从手机发送 CSV） | 其他数值：AdBlue 温度/压力/加热/NOx、IBS 电流/健康度/温度、DPF 负载 | 与 nf-gauges 的 CSV 格式兼容。`examples/definitions/scr-ibs-template.csv` 提供带占位符的模板：标识符须由车主核实。 |
| 故障存储 | `diag`，UDS `19 02 0D`、OBD `03`/`07` | DME/DDE 12、EGS 18、VTG 19、DSC 29、CAS/FEM 40、KOMBI 60、IHKA 78 | 仅驻车。显示代码与状态；宝马的故障文本不公开，因此不包含。 |

完整数据目录（单位、阈值及其出处）：[docs/data-catalog.md](docs/data-catalog.md)。

## 支持与验证等级

验证等级：**D** = 桌面 + 模拟数据 · **B** = 已为车机构建，通过 SDK 的 `check_module.py` 检查，已签名并通过 NBT Manager 的 `nbt-verify` 校验 · **V** = QNX 虚拟机或 [NBTFoundry 模拟器](https://github.com/NBTFoundry/simulator)（两者都需要授权的 QNX SDP 6.5；模拟器还需要 x86-64 Linux 电脑和您自己的固件：本项目目前不具备）· **C** = 实车。

| 车机 | 安装包 | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT，iDrive 4，x86（`NBT_…`），例如配备 Navigation Professional 的 F10/F11 LCI | `healthstudio-0.4.1-x86.nbt` | ✅（CPU 帧路径） | ✅ | 社区模拟器 | — |
| NBT EVO，iDrive 6，ARMv7（`NBTevo_…`） | `healthstudio-0.4.1.nbt` | ✅ | ✅ | 社区模拟器 | — |
| EntryNav2 | 无独立安装包 | — | — | 社区模拟器 | — |

| 功能 | D | B | C | 依赖 |
| --- | --- | --- | --- | --- |
| 总览、基础、进阶、电池、柴油、系统、趋势、专家 | ✅ | ✅ | — | 下列数据 |
| 覆盖率感知的健康判断、车辆配置 | ✅ 单元测试、截图 | ✅ | — | |
| 再生跟踪 | ✅ 单元测试（计数器、温度、中断） | ✅ | — | DDE 计数器 `44BF` 或 DPF 温度 |
| SCR / AdBlue、IBS 数值 | 仅模拟 | ✅ | — | 已核实标识符的定义文件（液位也可经 PID 85/9B） |
| 桌面回放、离线 HTML 报告 | ✅ 启动测试；工具已在模拟数据文件夹上运行 | — | — | |
| 数据质量：实时 / 计算值 / 已过期 / 不可用 / 本车不支持 | ✅ 单元与启动测试 | ✅ | — | |
| 行驶锁定（详细信息仅驻车；车速未知绝不视为驻车） | ✅ 单元测试、截图 | ✅ | — | 需要车速来源 |
| iDrive 车辆数据 | 模拟 | ✅ | — | NBT Manager 授权 `car-data`；NBT 上的名称未验证 |
| 发动机标准值（22 F4xx / OBD 01） | 模拟；解码器已单元测试 | ✅ | — | 带 bridge 1.26 runner 的 NBT Manager；能到达 DME 的通道（OBD 口接 ENET 时经网关，或经 MOST 通道） |
| DDE 厂商值（DPF 再生） | 模拟 | ✅ | — | 同上，并识别出 DDE 索引 |
| 读取故障存储（从不清除） | 模拟；解析器已单元测试 | ✅ | — | 同上 |
| 手机页面（Companion） | 已构建；未连手机运行 | ✅ | — | NBT Manager 0.8.0 及以上，已配对手机 |
| 二维码报告、历史记录、行程、机油与制动液提醒 | ✅ | ✅ | — | 制动液：需车机时钟已设置 |
| 分屏 / iDrive 状态栏 | — | — | — | SDK 在 NBT 上不提供；改用 NBT Manager 的**状态行**（`NO FINDING 10/12`，有异常时如 `CHECK 92C 12.0V`） |

[NBTFoundry 维护者确认](https://github.com/NBTFoundry/community-apps/pull/33#issuecomment-8063228804)社区 v0.4.1 在 NBT、NBT EVO 和 EntryNav2 模拟器上安装、启动、显示及退出均成功。这仅为外部 V 级证据，不代表 ECU、配对手机或实车验证。本地记录见 [docs/evidence/](docs/evidence/)；CI 工作流已配置，但尚未在本仓库运行过。目前尚未在任何实车上运行。[docs/compatibility.md](docs/compatibility.md) 列出了各车机与车型已知或预期能提供的数据，[docs/car-validation.md](docs/car-validation.md) 给出首次安全实车测试的步骤。

## 快速开始（桌面，无需车辆）

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap        # 按固定提交拉取 NBTFoundry SDK 与 manager，安装 NBT 工具链
tools/dev.sh image            # macOS/Windows：构建 Linux 桌面版所需的 Docker 镜像
tools/dev.sh test             # 桌面构建、核心、集成、策略及安装包自动化检查
tools/dev.sh shots            # 由模拟行驶生成 docs/screens/*.png
tools/dev.sh run demo-parked  # 在窗口中运行（Linux X11，或 macOS 上的 XQuartz）
tools/dev.sh demo             # 演示视频（英文、中文）输出到 dist/
```

桌面按键：方向键 = 拨动，回车 = 按下，退格 = 返回（BACK），Tab = 选项（OPTION），Esc = 退出。
模拟数据源（设置项 `source`，或环境变量 `NBT_SETTING_SOURCE`）：`demo`、`demo-parked`、`demo-std`（经典 NBT 在没有定义文件时对这台 F11 预期能提供的数据）、`demo-warning`，测试用的还有 `demo-nodata`、`demo-stale`、`demo-cardata`。
在桌面回放记录的会话：数据源 `demo` 加环境变量 `NBT_HS_REPLAY=path/to/session-0001.csv`（显示为“回放”）。由数据文件夹生成离线报告：`python3 tools/hs_report.py <文件夹> -o report.html`。

## 安装到车机

需要车机上已安装并正常运行 NBT Manager（[NBTFoundry 安装指南](https://nbtfoundry.github.io/install.html)），且车机已编码允许应用。**请先驻车，切勿在行驶中安装。**

1. 普通安装或升级请在 NBT Manager 手机应用的 Apps 中选择 [NBTFoundry 社区签名 0.4.1 Beta](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1)，无需开发者密钥。手动下载时核对发布页校验和：`shasum -a 256 -c SHA256SUMS --ignore-missing`。
   - 经典 NBT（例如 F11 LCI，软件以 `NBT_…` 开头）：`healthstudio-0.4.1-x86.nbt`
   - NBT EVO（`NBTevo_…`）：`healthstudio-0.4.1.nbt`
2. 仅在测试独立开发者版时，从[开发者预发布页](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1)下载独立签名包、校验和及公钥，或自行构建签名：`tools/dev.sh modules && tools/dev.sh package ~/.nbt/您的密钥.pem`（输出到 `dist/`）。添加一次开发者公钥：将 `release/developer-public.pem`（或您自己的公钥）拷到手机，在 NBT Manager 应用中进入 Car › Manage › Developer keys › Pick a key file，并在车机上确认相同的指纹。
3. 在车上打开 App Manager（NBT：MENU › Multimedia › App Manager），从 NBT Manager 手机应用发送 `.nbt`，并在车机屏幕上确认安装。
4. NBT Manager 会先进行一次无界面的健康检查，然后才会列出该应用。之后从 App Manager 启动。

**卸载：**在 NBT Manager（手机应用或车机屏幕）中移除 Health Studio。这会同时删除它在车机上的数据：历史记录、行程、保养标记和报告。
**回退：**保持相同签名来源。社区 0.4.1 序列号为 4001，接续社区 0.4.0 的 4000；开发者签名 0.4.1 的序列号为 5，不是社区版的直接升级路径。已装社区版请通过 Apps 更新，不要为了升级而卸载（会删除数据）。独立开发者签名渠道的旧版仍见 [0.3.0 开发者发布页](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.3.0)保留其安装包。使用 **NBT Manager 0.55.0 或更新版本**时，用同样方式从手机发送旧版安装包并在车机上确认。更早的 Manager 会拒绝旧版本，需先删除 Health Studio（同时删除数据），再安装 0.3.0。v0.3.0 不读取新版开发者模式偏好。
**不改动其他任何东西：**Health Studio 不添加自己的插件、编码、服务或开机项，安装完全由 NBT Manager 负责。

## 设置

在 NBT Manager 手机应用中修改。大多数设置即时生效，数据源在下次启动时生效。

| 设置 | 选项 |
| --- | --- |
| 数据源 | `auto`（iDrive 车辆数据 + 诊断）、`cardata`（完全不发送诊断请求）、`demo`、`demo-parked`、`demo-std`、`demo-warning` |
| 车辆配置 | `auto`（不做假设）、`f1x-n57`、`f11-n57-scr` |
| 单位；增压单位 | 公制/英制；bar/kPa/psi |
| 启动视图；进阶组 | overview/essential/advanced；engine/diesel/thermal/electrical/scr |
| 显示 | auto/day/night |
| 诊断请求速率 | `gentle`（2 次/秒，行驶时 1 次/秒）或 `normal`（4 次/秒，行驶时 2 次/秒） |
| 机油保养间隔；保留历史；厂商值；调试日志 | |

## 隐私与安全

- 所有数据都只保存在车机上该应用的私有目录中，不向任何地方发送：不读取 VIN、不读取位置、无账号、无云端（[docs/privacy.md](docs/privacy.md)）。
- 签名安装包只能向 NBT Manager 申请读取：`read` 与 `codes` 两类权限，从不申请 `clear`、`control` 或 `drive`。源码只构造 `22`、`01`、`03`、`07`、`19` 请求；两者都由测试强制保证（[docs/safety.md](docs/safety.md)）。
- 每秒只发送少量请求，行驶中更少；检测到其他诊断仪连接时会主动退让。

## 常见问题

**需要额外硬件吗？**不需要。它只使用车机通过 NBT Manager 能读取的数据。OBD 口不接 ENET 时发动机控制单元是否应答取决于车辆（MOST 通道）；iDrive 车辆数据则不需要任何额外硬件。

**为什么有些数值显示“本车不支持”？**发动机控制单元报告它没有该数值。Health Studio 只询问，从不假设。

**为什么专家视图被锁定？**车辆正在行驶，或车速未知。详细信息仅供驻车时使用。

**能清除故障码吗？**不能，这由设计和签名策略共同保证。如确有需要，请在驻车时使用专业诊断工具。

**能代替 ISTA 或维修厂吗？**不能。阈值只是通用参考，并非宝马技术规范。请以车辆自身的警告为准。

**升级宝马固件会把它删掉吗？**请遵循 NBT Manager 的建议：升级宝马固件前先移除 NBT Manager，升级后再重新安装。

## 文档

[架构](docs/architecture.md) · [架构决策记录](docs/adr/) · [数据目录](docs/data-catalog.md) · [兼容性](docs/compatibility.md) · [实车验证](docs/car-validation.md) · [开发](docs/development.md) · [发布](docs/release.md) · [社区目录提交](docs/community-submission.md) · [工程日志](docs/engineering-log.md) · [Agent 指南](docs/agent-guide.md) · [用户指南](docs/user-guide.md)（含中文说明）

项目：[更新日志](CHANGELOG.md) · [路线图](ROADMAP.md) · [贡献指南](CONTRIBUTING.md) · [安全](SECURITY.md) · [致谢](ACKNOWLEDGMENTS.md) · [AGENTS](AGENTS.md)

## 许可证

Copyright (c) 2026 NBT Health Studio contributors。以 **Mozilla Public License 2.0** 授权（[LICENSE](LICENSE)）。部分内容改编自 [NBTFoundry/template](https://github.com/NBTFoundry/template)（MPL-2.0）。第三方组件保留各自许可证：LVGL（MIT）、Montserrat 与 Noto Sans CJK（OFL-1.1）、picolibc（BSD 类）、NBT App SDK（MPL-2.0）等，均列于 [legal/NOTICE.txt](legal/NOTICE.txt)。另见 [ACKNOWLEDGMENTS.md](ACKNOWLEDGMENTS.md)。
