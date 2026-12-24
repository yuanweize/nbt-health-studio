<!-- SPDX-License-Identifier: MPL-2.0 -->
# User guide · 用户指南

## English

**Controls.** Turn or tilt the iDrive controller to move between views (the dots at the top show where you are; dim dots are locked while moving). Push to open a view's selection (Overview cards, Systems components, Trends values, Expert rows); turn to select; BACK to close the selection; BACK on a view returns to Overview; hold BACK to leave. In list views (Trip & history, Fault memory, Share report, Data sources) turn moves through the rows and tilt changes views. Push (or OPTION) on Advanced switches its set.

**Reading the screen.** Each system tile on Overview has a status in words, a colour **and** a shape:
filled green = *Checked OK* (its key values are live and within guidance); hollow muted-green ring = *Partly checked* (what is live is fine, but key values are missing); hollow grey square = *Not monitored* (fitted, but nothing can read it yet, e.g. SCR without a definition file); hollow grey = *No data*; muted amber = *Stale*; filled blue / amber / red = *Note* / *Attention* / *Critical*. The bar under each tile shows how many key values are live. The banner says how many systems were fully checked ("10/12"): "No findings" never means more than what was checked. "Stale" values are the last ones received, greyed, never judged. "Not on this car": the car said it has no such value. DEMO (violet): simulated data; REPLAY: a recorded session.

**Vehicle profile.** In the phone app's settings choose `f11-n57-scr` for an F11 530d whose workshop tool lists an SCR unit, `f1x-n57` for any F10/F11 with an N57, or `auto` to assume nothing. The profile says what is fitted and on what evidence; what the car answers adds evidence. Data sources shows it.

**Battery & charging, Diesel aftertreatment** (parked). The charge state says whether it is *measured* (battery sensor current, from a definition file) or *estimated from voltage*. BMW's energy management lets the voltage sit near 12.5–13 V while driving on purpose ("Holding"). Regenerations are recorded with their evidence: "DDE counter" (the engine computer's counter went back: completed), "DDE flag", or "by temperature" (estimated).

**Fault explanations.** In Fault memory, push on a code: the meaning (generic SAE text for a few common codes; BMW unit codes are not decoded), what the status means, the system concerned, and where to check. Confirm with a workshop tool before replacing anything.

**Oil service reminder.** After an oil change, parked: Trip & history › Mark oil service done › Mark. The interval is a setting (10 000–30 000 km). It uses the odometer from iDrive.

**Fault memory.** Parked: Fault memory › Read fault memory now. Health Studio reads, never clears. On the phone page each code has a web search.

**Report.** Share report shows a QR code with a plain-text summary any phone camera reads offline; "Save report" writes `report.md` on the head unit.

## 简体中文

**操作。**旋转或拨动 iDrive 控制器在视图间切换（顶部圆点表示当前位置；暗色圆点表示行驶中已锁定）。按下进入当前视图的选择模式（总览卡片、系统部件、趋势数值、专家行），旋转进行选择，按返回退出选择；在视图中按返回回到总览；长按返回退出应用。在列表视图（行程与历史、故障存储、分享报告、数据来源）中，旋转在行间移动，拨动切换视图。在进阶视图中按下（或 OPTION）切换数值组。

**读懂屏幕。**总览上每个系统磁贴都用文字、颜色**和**形状表示状态：实心绿色 =“检查正常”（关键数值实时且在参考范围内）；空心浅绿圆环 =“部分检查”（已有数值正常，但缺少关键数值）；空心灰色方块 =“未监测”（已装备但暂无可读数据源，例如没有定义文件时的 SCR）；空心灰色 =“无数据”；暗琥珀色 =“已过期”；实心蓝/琥珀/红 =“提示/注意/严重”。磁贴下方的条表示关键数值的实时比例。顶部横幅显示完整检查的系统数（如“10/12”）：“无异常”只代表已检查的部分。“已过期”是最后收到的数值，灰显且不参与判断。“本车不支持”：车辆报告没有该数值。演示（紫色）：模拟数据；回放：记录的会话。

**车辆配置。**在手机应用设置中，诊断仪控制单元列表中有 SCR 的 F11 530d 选择 `f11-n57-scr`，任意 F10/F11 N57 选择 `f1x-n57`，不做假设选择 `auto`。配置说明哪些系统已装备及其依据；实车应答会增加依据。可在“数据来源”中查看。

**电池与充电、柴油后处理**（驻车）。充电状态会注明是“实测电流”（来自定义文件的蓄电池传感器电流）还是“由电压估算”。宝马能量管理会在行驶中有意让电压保持在约 12.5–13 V（“保持”）。再生记录会注明依据：“DDE 计数”（发动机控制单元计数器归零：已完成）、“DDE 标志”或“按温度判断”（估算）。

**故障解释。**在故障存储中对某个故障码按下：显示含义（少数常见代码为 SAE 通用含义；宝马控制单元代码不解码）、状态含义、涉及系统和建议核对方向。更换任何零件前请先用诊断仪确认。

**机油保养提醒。**换完机油后，在驻车状态下：行程与历史 › 标记已完成机油保养 › 标记。保养间隔在设置中选择（10000–30000 公里），使用 iDrive 的总里程。

**故障存储。**驻车时：故障存储 › 立即读取故障存储。Health Studio 只读取，从不清除。手机页面上每个故障码都有网络搜索按钮。

**报告。**分享报告页显示一个二维码，内含纯文本摘要，任何手机相机都能离线读取；“将报告保存到车机”会在车机上写入 `report.md`。
