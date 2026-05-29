# Agent 项目规则

## 1. 项目定位

本项目是 MATLAB/Simulink 电力电子仿真项目，围绕《电力电子装置与系统》第一次仿真作业展开。核心对象包括：

- DC-DC Boost 变换器电压闭环控制。
- 三相 DC-AC 逆变器恒压恒频控制。

本文件只记录长期稳定、对后续协作有持续价值的项目规则。不要在本文件中记录一次性任务、临时计划、阶段完成状态、聊天总结或会频繁变化的外部资料。

## 2. 技术栈与工具

- 主要平台：MATLAB / Simulink。
- 推荐模块库：Simscape Electrical 或 Simulink 电力电子相关模块。
- 模型文件格式：`.slx`。
- 参数脚本格式：`.m`。
- 文档格式：Markdown。
- 结果图片格式：优先使用 `.png`。

## 3. 推荐目录约定

```text
docs/          项目文档、执行计划、架构说明
models/        Simulink 模型
scripts/       参数初始化脚本和仿真运行脚本
results/       仿真数据、导出波形、测试记录
screenshots/   仿真成功截图和模型截图
```

## 4. 命名约定

- Boost 模型建议命名为 `boost_closed_loop.slx`。
- 三相逆变器模型建议命名为 `three_phase_inverter.slx`。
- Boost 参数脚本建议命名为 `init_boost_params.m`。
- 逆变器参数脚本建议命名为 `init_inverter_params.m`。
- 运行脚本建议使用 `run_*_sim.m` 格式。
- 截图文件名使用两位编号加说明，例如 `01_main_circuit.png`。

## 5. 代码与模型风格

- 参数集中写在初始化脚本中，避免散落在 Simulink 模块内部。
- 关键参数使用清晰变量名，例如 `L_boost`、`C_boost`、`R_load`、`fsw_boost`、`Vdc_inv`。
- Simulink 模型应按信号流从左到右布置。
- 主电路、控制器、PWM、测量与显示模块应分区清楚。
- 复杂控制部分建议使用 Subsystem 封装。
- Scope 和 To Workspace 信号命名应能反映物理意义。
- 单位要写进参数注释或模块标注中。

## 6. 稳定参数基线

### Boost

| 参数 | 数值 |
|---|---:|
| Vref | 24V，阶跃后 36V |
| L | 200 uH |
| C | 50 uF |
| R | 10 ohm |
| fsw | 50 kHz |
| PI Kp | 0.0130 |
| PI Ki | 8.1579 |

### 三相 DC-AC 逆变器

| 参数 | 数值 |
|---|---:|
| Vdc | 700V |
| Lf | 0.0056H |
| C | 4.5034e-6F |
| Zload | 10 ohm |
| fsw | 10 kHz |
| omega | 100*pi |
| 电流环 Kp | 0.3 |
| 电流环 Ki | 30 |
| 电压环 Kp | 2 |
| 电压环 Ki | 100 |
| Uprefd | 311 |
| Uprefq | 0 |

## 7. 常用运行指令

在 MATLAB 中进入项目根目录后，建议按以下方式运行：

```matlab
run("scripts/init_boost_params.m")
open_system("models/boost_closed_loop.slx")
sim("models/boost_closed_loop.slx")
```

```matlab
run("scripts/init_inverter_params.m")
open_system("models/three_phase_inverter.slx")
sim("models/three_phase_inverter.slx")
```

如果创建了封装运行脚本，优先运行：

```matlab
run("scripts/run_boost_sim.m")
run("scripts/run_inverter_sim.m")
```

## 8. 已知陷阱

- Boost PI 输出必须限幅，避免占空比小于 0 或大于 1。
- PWM 比较方向错误会导致占空比逻辑反向。
- Boost 电压测量正负端接反会导致闭环失稳。
- 高频开关仿真需要合适的求解器和步长。
- 三相逆变器上下桥臂驱动必须互补，避免直通。
- dq 变换的角度、相序和符号约定必须全模型一致。
- 311V 是 220Vrms 对应的相电压峰值，不应误当作线电压 RMS。
- 负载侧电压测量点应在 LC 滤波器之后。
- 如果模型依赖工作区变量，必须先运行对应初始化脚本。

## 9. 仿真结果要求

- Boost 闭环应能稳定跟踪 24V。
- Boost 阶跃测试应在 0.04s 后从 24V 跟踪到 36V。
- 三相逆变器应输出 50Hz 三相交流电。
- 三相逆变器稳态相电压峰值应约为 311V。
- 最终报告必须保留仿真成功截图。
- 截图应保存到 `screenshots` 目录，并按子系统分类。

## 10. 文档维护规则

- 阶段推进、测试状态和临时问题记录应写入 `docs/分阶段执行计划与测试.md` 或单独测试日志，不写入本文件。
- 外部教材、网页、第三方长文档内容不应复制进本文件。
- 已完成的一次性任务不要追加到本文件。
- 若参数基线发生正式变更，应同步更新本文件和相关初始化脚本。
- 若目录结构发生正式变更，应同步更新本文件和 `docs/架构概览.md`。
