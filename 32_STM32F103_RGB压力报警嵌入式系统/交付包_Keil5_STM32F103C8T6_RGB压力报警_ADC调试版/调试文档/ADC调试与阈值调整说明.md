# ADC 调试与阈值调整说明

## 1. Keil Debug 时优先 Watch 哪个变量

最重要的变量：

```c
g_app_debug_pressure_raw
```

它表示当前压力传感器经过 16 次平均滤波后的 ADC 值，范围大约是：

```text
0 - 4095
```

建议同时加入 Watch 的变量：

| 变量 | 作用 |
| --- | --- |
| `g_app_debug_pressure_raw` | 当前压力 ADC 滤波值，最重要 |
| `g_app_debug_pressure_peak` | 本次按压过程中的峰值 |
| `g_app_debug_light_threshold` | 轻压阈值，默认 1200 |
| `g_app_debug_heavy_threshold` | 重压阈值，默认 2400 |
| `g_app_debug_release_threshold` | 释放阈值，自动比轻压阈值低一点 |
| `g_app_debug_pressure_state` | 压力状态：0 释放，1 候选判断，2 已触发 |
| `g_app_debug_alarm_level` | 报警等级：0 无，1 轻压，2 重压 |
| `g_app_debug_sample_count` | 采样次数，用来确认程序正在运行 |

## 2. 怎么记录 ADC 数值

进入 Debug 后，打开 Watch 窗口，加入：

```c
g_app_debug_pressure_raw
```

然后记录三组值：

| 状态 | 需要记录 |
| --- | --- |
| 不按压力传感器 | 空闲 ADC 值 |
| 正常轻压 | 轻压 ADC 值 |
| 用力重压 | 重压 ADC 值 |

例如如果你测到：

```text
不按：80
轻压：450
重压：1300
```

那当前默认阈值 `1200 / 2400` 就明显太高，轻压很难触发，重压也可能触发不了。

## 3. 阈值怎么改

代码现在把阈值做成了可以 Watch 的全局变量：

```c
g_app_debug_light_threshold
g_app_debug_heavy_threshold
```

调试时可以先在 Watch 里临时改数值测试。

建议设置方法：

```text
轻压阈值 = 空闲值 和 轻压值之间，略靠近轻压值
重压阈值 = 轻压值 和 重压值之间，略靠近重压值
```

例如：

```text
不按：80
轻压：450
重压：1300
```

可以先试：

```text
g_app_debug_light_threshold = 300
g_app_debug_heavy_threshold = 900
```

测试稳定后，再把代码里的默认值改掉：

```c
#define APP_LIGHT_THRESHOLD_DEFAULT   300U
#define APP_HEAVY_THRESHOLD_DEFAULT   900U
```

文件位置：

```text
20260510/Core/Src/app.c
```

## 4. 为什么重压会先经过轻压

线性压力传感器的 ADC 值是连续变化的，所以从不按到重压一定会经过轻压区间。

现在代码已经加了一个短暂判断窗口：

```c
#define APP_DECISION_WINDOW_MS        160U
```

含义是：

- 第一次超过轻压阈值时，不立刻亮绿灯。
- 先等待约 160ms。
- 这段时间内如果峰值达到重压阈值，就直接亮红灯。
- 如果没有达到重压阈值，才亮绿灯。

如果你按得特别慢，先亮绿再变红仍然是正常现象，因为传感器真实经过了轻压状态。

## 5. 为什么要弯曲弹一下灯才亮

这种现象一般不是程序主循环问题，优先检查下面几项：

1. 阈值太高。
   - 用 `g_app_debug_pressure_raw` 看实际 ADC。
   - 如果普通按压数值远低于 1200，就先降低轻压阈值。

2. 压力传感器分压电阻不合适。
   - FSR 需要和固定电阻组成分压。
   - 如果固定电阻不合适，轻压时电压变化会很小。

3. PA0 输入电压范围不对。
   - PA0 只能输入 0-3.3V。
   - 不能把 5V 模拟输出直接接 PA0。

4. 没有共地。
   - 压力模块、STM32、下载器必须 GND 共地。

5. 传感器机械受力方式不对。
   - FSR 需要稳定压在有效区域。
   - 只靠弯曲或弹一下才亮，说明压力没有稳定传到敏感区域，或者电路输出幅度太小。

## 6. 推荐现场调试顺序

1. Keil 进入 Debug。
2. Watch 加入 `g_app_debug_pressure_raw`。
3. 不按、轻压、重压各记录 3 次数值。
4. 临时修改 `g_app_debug_light_threshold` 和 `g_app_debug_heavy_threshold`。
5. 确认轻压绿灯、重压红灯稳定。
6. 把最终阈值写回 `20260510/Core/Src/app.c`。
7. 重新 Build 和 Download。
