<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="release/icon.png" alt="" width="96"></p>

<h1 align="center">NBT Health Studio 车辆健康工作室</h1>

<p align="center">
  <b>在宝马 iDrive 屏幕上查看车辆健康、实时数据、工程细节与历史记录。</b><br>
  运行于 <a href="https://github.com/NBTFoundry/manager">NBT Manager</a> 的开源应用，支持经典 NBT（iDrive 4）与 NBT EVO（iDrive 6）。
</p>

<p align="center">
  <a href="README.md">English</a> · <b>简体中文</b>
</p>

> **警告：在车机上安装软件可能导致车机损坏（变砖）。** 请先阅读[风险与责任声明](DISCLAIMER.md)。
> Health Studio 在设计上**严格只读**：从不清除故障码，从不编码、刷写或执行任何动作。详细视图与故障读取**仅在驻车时可用**。
> 本项目不是宝马产品，与宝马公司（BMW AG）及 NBTFoundry 均无隶属或背书关系。BMW、iDrive、NBT 为 BMW AG 的商标。

<p align="center">
  <img src="docs/screens/zh/overview.png" alt="总览：一眼看清所有系统健康状态" width="720">
</p>

## 这是什么

Health Studio 把 iDrive 屏幕变成一个克制、清晰的车辆健康控制台：

- **总览**：一个总体结论，加上十一个系统（发动机、冷却、润滑、进气与增压、供油、电气、排气与 DPF、传动、底盘、空调环境、整车）。每个系统只根据**新鲜**数据判断；没有数据就显示“无数据”，绝不显示为“正常”。
- **基础**：适合日常驾驶的大字号核心数值：转速、冷却液、机油、供电电压、燃油。
- **进阶**：八项数值，带 10 分钟迷你曲线和本次会话最低/最高值；提供发动机、柴油、热管理三组。
- **系统**：进气、涡轮、发动机、燃油、冷却、润滑、排气、DPF、SCR、电气、变速箱、底盘、OBD 的交互式示意图。选中部件即可查看其数值及判断依据。这是示意图，不是您车辆的 CAD 图纸。
- **趋势**：任意数值最近 10 分钟的曲线；没有新鲜数据的时段显示为断开。
- **专家**（驻车）：每一项数值的单位、质量（实时 / 计算值 / 已过期 / 不可用 / 本车不支持）、时长、精确来源路径（如 `UDS 22 F405 · DME/DDE 12`、`iDrive 车辆数据 · engine.temperature`）、本次统计与参考值。
- **故障存储**（驻车）：排放故障码（OBD 03/07）以及七个控制单元的故障存储（UDS 19 02），按 ISO 14229 解析状态字节，手机上可对每个故障码进行网络搜索。**从不清除。**
- **行程与保养**：当前行程、最近行程，以及由您自行设定的机油保养提醒。
- **分享报告**：纯文本摘要以**二维码**显示，任何手机相机都能离线读取；同时可在车机上保存 Markdown 报告。
- **数据来源**：车辆授权和应答了什么：iDrive 车辆数据、诊断路径（网关或 MOST 通道）、发动机控制单元标识、请求速率。
- **手机页面**：通过 NBT Manager 自带的 Companion 显示总览、所有数值及其质量、故障存储（带搜索）和行程。全程本地运行，无云端、无账号。

支持七种语言（English、简体中文、Deutsch、Français、Italiano、Español、日本語），沿用 NBT Manager 的 BMW、MINI、Supra 主题，支持公制/英制、bar/kPa/psi、昼/夜模式。

| 基础（高速） | 进阶：DPF 再生时的柴油组 |
| --- | --- |
| ![](docs/screens/zh/essential-motorway.png) | ![](docs/screens/zh/advanced-diesel-regen.png) |
| **系统** | **专家** |
| ![](docs/screens/zh/systems.png) | ![](docs/screens/zh/expert.png) |
| **故障存储** | **分享报告（离线二维码）** |
| ![](docs/screens/zh/faults.png) | ![](docs/screens/zh/report-qr.png) |
| **过期数据灰显并标注** | **行驶中锁定** |
| ![](docs/screens/zh/essential-stale.png) | ![](docs/screens/zh/locked-while-moving.png) |

所有截图均由应用自身代码根据**模拟行驶**数据绘制（`make shots`），并标有“演示”。真实桌面窗口截图见 [docs/screens/desktop-app-gl.png](docs/screens/desktop-app-gl.png)，经典 NBT 的 CPU 帧渲染路径见 [desktop-app-cpu-frames.png](docs/screens/desktop-app-cpu-frames.png)。没有任何截图来自真实车辆。

## 数据从哪里来

| 来源 | 途径 | 内容 | 说明 |
| --- | --- | --- | --- |
| iDrive 车辆数据（CDS） | NBT Manager 能力 `car-data` | 转速、冷却液与机油温度、扭矩、车速、挡位、总里程、驻车制动、蓄电池电量、油量与续航、车外温度、胎压状态、发动机信息 | 共 13 项，不读取 VIN，不读取位置。格式来自 NBT EVO 固件；在经典 NBT 上**尚未验证**。 |
| 发动机控制单元标准值 | NBT Manager 能力 `diag`，UDS `22 F4xx` 或 OBD 模式 01 | 负荷、增压（歧管压力 − 大气压）、目标增压、空气流量、共轨压力、燃油流量、排气温度、DPF 压力与温度、供电电压、故障灯与故障码数量等 | **能力发现**：只请求发动机控制单元支持位图中列出的项目。 |
| 发动机控制单元厂商值 | 同上，`22` | DPF 距上次再生里程、再生平均间隔、DPF 入口温度、目标增压（DDE 7.x，含 N57）；8HP 变速箱油温 | 上游（nf-gauges）有记录；属于**实验性**：只尝试一次，控制单元拒绝后永久不再请求。 |
| 定义文件 | NBT Manager 能力 `files`（从手机发送 CSV） | 其他任何数值，例如 IBS 蓄电池数据 | 与 nf-gauges 的 CSV 格式兼容，一份文件两个应用都能用。 |
| 故障存储 | `diag`，UDS `19 02 0D`、OBD `03`/`07` | DME/DDE 12、EGS 18、VTG 19、DSC 29、CAS/FEM 40、KOMBI 60、IHKA 78 | 仅驻车。显示代码与状态；宝马的故障文本不公开，因此不包含。 |

完整数据目录（单位、阈值及其出处）：[docs/data-catalog.md](docs/data-catalog.md)。

## 支持与验证等级

验证等级：**D** = 桌面 + 模拟数据 · **B** = 已为车机构建，通过 SDK 的 `check_module.py` 检查，已签名并通过 NBT Manager 的 `nbt-verify` 校验 · **V** = QNX 虚拟机 · **C** = 实车。

| 车机 | 安装包 | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT，iDrive 4，x86（`NBT_…`），例如配备 Navigation Professional 的 F10/F11 LCI | `healthstudio-0.1.0-x86.nbt` | ✅（CPU 帧路径） | ✅ | — | — |
| NBT EVO，iDrive 6，ARMv7（`NBTevo_…`） | `healthstudio-0.1.0.nbt` | ✅ | ✅ | — | — |
| EntryNav2 | 未打包 | — | — | — | — |

| 功能 | D | B | C | 依赖 |
| --- | --- | --- | --- | --- |
| 总览、基础、进阶、系统、趋势、专家 | ✅ | ✅ | — | 下列数据 |
| 数据质量：实时 / 计算值 / 已过期 / 不可用 / 本车不支持 | ✅ 单元与启动测试 | ✅ | — | |
| 行驶锁定（详细信息仅驻车；车速未知绝不视为驻车） | ✅ 单元测试、截图 | ✅ | — | 需要车速来源 |
| iDrive 车辆数据 | 模拟 | ✅ | — | NBT Manager 授权 `car-data`；NBT 上的名称未验证 |
| 发动机标准值（22 F4xx / OBD 01） | 模拟；解码器已单元测试 | ✅ | — | 带 bridge 1.26 runner 的 NBT Manager；能到达 DME 的通道（OBD 口接 ENET 时经网关，或经 MOST 通道） |
| DDE 厂商值（DPF 再生） | 模拟 | ✅ | — | 同上，并识别出 DDE 索引 |
| 读取故障存储（从不清除） | 模拟；解析器已单元测试 | ✅ | — | 同上 |
| 手机页面（Companion） | 已构建；未连手机运行 | ✅ | — | NBT Manager 0.8.0 及以上，已配对手机 |
| 二维码报告、历史记录、行程、机油提醒 | ✅ | ✅ | — | |
| 分屏 / iDrive 状态栏 | — | — | — | SDK 在 NBT 上不提供；改用 NBT Manager 的**状态行**（`OK 92C 14.1V`） |

目前尚未在任何实车上运行。[docs/compatibility.md](docs/compatibility.md) 列出了各车机与车型已知或预期能提供的数据，[docs/car-validation.md](docs/car-validation.md) 给出首次安全实车测试的步骤。

## 快速开始（桌面，无需车辆）

```sh
git clone <本仓库> nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap        # 按固定提交拉取 NBTFoundry SDK 与 manager，安装 NBT 工具链
tools/dev.sh image            # macOS/Windows：构建 Linux 桌面版所需的 Docker 镜像
tools/dev.sh test             # 桌面构建、260 项单元检查、16 项启动/策略/安装包测试
tools/dev.sh shots            # 由模拟行驶生成 docs/screens/*.png
tools/dev.sh run demo-parked  # 在窗口中运行（Linux X11，或 macOS 上的 XQuartz）
```

桌面按键：方向键 = 拨动，回车 = 按下，退格 = 返回（BACK），Tab = 选项（OPTION），Esc = 退出。
模拟数据源（设置项 `source`，或环境变量 `NBT_SETTING_SOURCE`）：`demo`、`demo-parked`、`demo-warning`、`demo-nodata`，测试用的还有 `demo-stale`、`demo-cardata`。

## 安装到车机

需要车机上已安装并正常运行 NBT Manager（[NBTFoundry 安装指南](https://nbtfoundry.github.io/install.html)），且车机已编码允许应用。**请先驻车，切勿在行驶中安装。**

1. 构建并签名（或使用发布版）：`tools/dev.sh modules && tools/dev.sh package ~/.nbt/您的密钥.pem`，安装包输出到 `dist/`：
   - 经典 NBT（例如 F11 LCI）：`healthstudio-0.1.0-x86.nbt`
   - NBT EVO：`healthstudio-0.1.0.nbt`
2. 在 NBTFoundry 社区目录为其签名之前，需先添加一次开发者公钥：将 `release/developer-public.pem`（或您自己的公钥）拷到手机，在 NBT Manager 应用中进入 Car › Manage › Developer keys › Pick a key file，并在车机上确认相同的指纹。
3. 在车上打开 App Manager（NBT：MENU › Multimedia › App Manager），从 NBT Manager 手机应用发送 `.nbt`，并在车机屏幕上确认安装。
4. NBT Manager 会先进行一次无界面的健康检查，然后才会列出该应用。之后从 App Manager 启动。

**卸载：**在 NBT Manager（手机应用或车机屏幕）中移除 Health Studio。这会同时删除它在车机上的数据：历史记录、行程、保养标记和报告。
**回退：**用同样方式安装旧版安装包即可；NBT Manager 允许以任意序号安装应用，包括更旧的版本。
**不改动其他任何东西：**Health Studio 不添加自己的插件、编码、服务或开机项，安装完全由 NBT Manager 负责。

## 设置

在 NBT Manager 手机应用中修改。大多数设置即时生效，数据源在下次启动时生效。

| 设置 | 选项 |
| --- | --- |
| 数据源 | `auto`（iDrive 车辆数据 + 诊断）、`cardata`（完全不发送诊断请求）、`demo`、`demo-parked`、`demo-warning`、`demo-nodata` |
| 单位；增压单位 | 公制/英制；bar/kPa/psi |
| 启动视图；进阶组 | overview/essential/advanced；engine/diesel/thermal |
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
