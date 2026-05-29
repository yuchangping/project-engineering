# MATLAB / Simulink 仿真实操指南

## 1. 打开项目

在 MATLAB 命令行执行：

```matlab
cd('D:\辅导\37_媛媛机械臂_matlab仿真')
open_system('ARM2024slx.slx')
```

打开后先做两件事：

1. 查看 Diagnostic Viewer 是否有红色错误。
2. 点击 Update Diagram，确认模型结构无致命问题。

## 2. 优先修复 STEP 路径

当前 File Solid 使用个人绝对路径。建议建立：

```text
assets/step/
```

然后把 5 个 STEP 文件复制进去，并在每个 File Solid 中重新选择对应文件。

修复后建议另存：

```matlab
save_system('ARM2024slx','ARM2024slx_step_fixed.slx')
```

## 3. 检查目标可达性

在 MATLAB 命令行执行：

```matlab
L1 = 0.5;
L2 = 0.4;
L3 = 0.3;
L4 = 0.4;

xd = 1.5;
yd = 1.2;
zd = 1.3;
angel = pi/3;

r = sqrt(xd^2 + yd^2);
rw = r - L4*cos(angel);
zw = zd - L1 - L4*sin(angel);
D_raw = (rw^2 + zw^2 - L2^2 - L3^2)/(2*L2*L3)
```

判断：

- `abs(D_raw)<=1`：当前等效杆长可达。
- `abs(D_raw)>1`：当前等效杆长不可达，需要调整 `L1-L4`、模型比例或轨迹目标。

## 4. 优化轨迹模块

期望轨迹应满足：

```matlab
tau = min(max(t,0),5);
xd = 1.5*tau/5;
yd = 1.2*tau/5;
zd = 0.5 + 0.8*tau/5;
angel = (pi/3)*tau/5;
```

当前 `Fcn3=(pi/3)*(u>=5)` 是阶跃信号。建议把末端角也改成连续变化，这样 PID 更容易稳定。

## 5. 检查逆运动学模块

打开 MATLAB Function，确认以下内容：

- 输入为 `xd, yd, zd, angel`。
- 输出为 `q1, q2, q3, q4`。
- 杆长参数与最终模型一致。
- `D` 限幅前最好保留 `D_raw` 作为调试量。
- 输出角度单位为 rad。

## 6. 调试 PID

建议顺序：

1. 先只看 `q1-q4` 是否连续。
2. 再看每个关节实际角是否跟踪目标角。
3. 若振荡，先降低 `P` 或去掉 `I`。
4. 若跟踪慢，逐步增加 `P`。
5. 若有稳态误差，小幅增加 `I`。
6. 每次改完保存模型备份并记录参数。

## 7. 验收数据

最终必须记录：

| 时间 | 必查内容 |
|---|---|
| `0 s` | 初始位置和截图 |
| `2.5 s` | 运动中位置和截图 |
| `5 s` | 到达目标位置、姿态角 60 deg |
| `10 s` | 保持目标位置和姿态 |

建议保存的输出：

- `outputs/screenshots/model_overview.png`
- `outputs/screenshots/t0_initial.png`
- `outputs/screenshots/t25_motion.png`
- `outputs/screenshots/t5_target.png`
- `outputs/videos/simulation_10s.mp4`

## 8. 最终提交前检查

- 模型另存为 `M+学号.slx`。
- 仿真停止时间为 `10`。
- STEP 文件不依赖个人绝对路径。
- 末端位置在 `t=5 s` 到达 `(1.5,1.2,1.3)` 附近。
- 末端姿态在 `t=5 s` 接近 `60 deg`。
- `t=5-10 s` 位置和姿态保持。
- 文档中参数、截图、代码片段与模型一致。
