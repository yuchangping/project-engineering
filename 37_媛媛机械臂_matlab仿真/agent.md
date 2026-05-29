# agent.md

## 项目定位

这是一个 MATLAB / Simulink / Simscape Multibody 机械原理课程设计项目，目标是完成 4 自由度机械臂运动仿真，并按课程要求提交 Multibody 模型、10 秒仿真视频和 2 页作业文档。

当前核心文件：

- `ARM2024slx.slx`：当前机械臂仿真模型。
- `[202604]“机械原理课程设计”个人作业.pdf`：课程要求。
- `docs/`：项目阶段流程、测试计划和架构说明。

## 技术栈与框架

- MATLAB R2025b 优先。
- Simulink。
- Simscape。
- Simscape Multibody。
- Stateflow / MATLAB Function。
- STEP 几何文件通过 File Solid 导入。

## 模型事实

- 模型包含 4 个 Revolute Joint。
- 模型包含 `base`、`arm1`、`arm2`、`arm3`、`arm4` 五个主要 File Solid。
- 当前逆运动学模块输入为 `xd, yd, zd, angel`，输出为 `q1, q2, q3, q4`。
- 当前逆运动学杆长参数为：
  - `L1 = 0.5`
  - `L2 = 0.4`
  - `L3 = 0.3`
  - `L4 = 0.4`
- 当前课程目标位置为 `(1.5, 1.2, 1.3)`，目标末端角为 `pi/3 rad`。
- 当前仿真总时长要求为 10 秒。
- 课程要求 0-5 秒到达目标，5-10 秒保持。

## 代码与模型风格约定

- MATLAB 代码变量尽量语义清晰，单位明确。
- 角度内部优先使用 rad，展示或文档中可换算为 deg。
- 不混用 `angle` 与 `angel`。现有模型中已有 `angel`，修改时要么全局统一更名，要么保持现状并在文档中解释。
- 杆长、目标位置、目标姿态等关键参数不要散落在多个模块中；后续应优先集中到模型工作区或初始化脚本。
- 修改 Simulink 模型前先记录原始参数，尤其是 PID、Revolute Joint、Rigid Transform、Converter 单位。
- 文档中的公式必须与 MATLAB Function 内实际代码一致。
- 文件名和目录名可以保留中文，但提交模型文件必须按课程要求命名为 `M+学号.slx`。

## 已知陷阱

- `ARM2024slx.slx` 内 File Solid 曾引用个人绝对路径下的 STEP 文件，例如 `D:\HUAWEI\Documents\机械原理课程设计\...`。这会导致换电脑或换目录后几何丢失。
- 当前 `Fcn3` 表达式为 `(pi/3)*(u>=5)`，末端角度可能在 5 秒突变，容易引起控制冲击。
- 需要确认 Switch 是否把轨迹时间限制在 5 秒，否则 `t>5` 后位置目标可能继续增长。
- 当前 `D=max(min(D,1),-1)` 可以避免 `acos` 报错，但也可能掩盖目标不可达。
- 逆运动学杆长必须与 STEP 几何和 Rigid Transform 位置一致，否则末端实际位置会偏离目标。
- PID 当前初值 `P=1, I=1, D=0` 只是初步参数，不代表最终稳定。
- Revolute Joint 角度、Simulink-PS Converter、PS-Simulink Converter 的单位必须一致。
- R1 应沿基础坐标系 z 轴，R2/R3/R4 应沿基础坐标系 x 轴；仅看动画不够，必须检查坐标系。

## 常用检查指令

在 PowerShell 中列出项目文件：

```powershell
Get-ChildItem -Force
```

递归列出文件，优先使用 `rg`：

```powershell
rg --files
```

如果需要检查 `.slx` 内部结构，可把 `.slx` 当作 zip 读取：

```powershell
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip=[System.IO.Compression.ZipFile]::OpenRead('ARM2024slx.slx')
$zip.Entries | Select-Object FullName,Length
$zip.Dispose()
```

检查模型元信息时优先读取：

```text
metadata/coreProperties.xml
metadata/mwcorePropertiesReleaseInfo.xml
simulink/configSet0.xml
simulink/systems/system_root.xml
simulink/stateflow/chart_14.xml
```

## 测试优先级

每次较大修改后按以下顺序测试：

1. 模型能打开。
2. Update Diagram 无致命错误。
3. STEP 几何显示正常。
4. 4 个关节轴线符合要求。
5. 逆运动学输出无 NaN/Inf。
6. 0-5 秒期望轨迹线性到目标。
7. 5-10 秒期望轨迹保持。
8. 关节实际角跟踪目标角。
9. 末端 `t=5 s` 到达 `(1.5,1.2,1.3)` 附近。
10. 末端 `t=10 s` 仍保持在目标附近。

## 文档维护规则

- `docs/项目工作分阶段流程.md` 记录项目整体流程和阶段目标。
- `docs/分阶段执行计划与测试.md` 记录每阶段执行步骤、测试项和验收标准。
- `docs/架构概览.md` 记录当前模型结构、数据流、模块职责和架构风险。
- 最终作业文档可以单独建立，不要把临时测试记录直接混进最终提交文档。

## 不应写入本文件的内容

- 一次性聊天需求。
- 临时尝试结果。
- 每次调参的流水账。
- 经常变化的提交时间、邮箱、课程群通知等信息。
- 大段第三方官方文档。
- 与本机械臂项目无关的通用规则。

## 协作原则

- 先保护可运行模型，再做结构调整。
- 先用数据验证，再做截图和视频。
- 对 `.slx` 做修改时要小步保存，避免一次改动太多无法定位问题。
- 遇到目标不到位时，优先按“轨迹输入、逆运动学、几何尺寸、关节轴线、控制器、传感器坐标系”的顺序排查。
