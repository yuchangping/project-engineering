# ADC 调试与阈值调整说明

## 1. 现在为什么空闲值是 2057

你现在测到压力传感器一开始维持在 `2057` 附近，这说明传感器或调理模块的输出不是从 0V 开始，而是有一个中点基准电压。

STM32F103 的 12 位 ADC 范围是：

```text
0 - 4095
```

`2057` 大约就是中间值，接近 1.65V。这个现象本身不一定是坏的，但程序不能再直接用 ADC 原始值判断轻压/重压。

现在代码已经改成：

```text
按压力度 = abs(当前 ADC 值 - 上电校准的空闲基准值)
```

也就是说，空闲值是 `2057` 没关系，只要按压后 ADC 离 2057 变远，就能识别压力。

## 2. Keil Debug 时应该 Watch 哪些变量

最重要的变量现在是：

```c
g_app_debug_pressure_delta
```

它表示当前 ADC 值相对空闲基准值的变化量，也就是程序真正用来判断轻压/重压的值。

建议 Watch 这些变量：

| 变量 | 作用 |
| --- | --- |
| `g_app_debug_pressure_raw` | 当前 ADC 原始滤波值，例如空闲约 2057 |
| `g_app_debug_pressure_baseline` | 上电时自动校准出的空闲基准值 |
| `g_app_debug_pressure_delta` | 当前压力变化量，最重要 |
| `g_app_debug_pressure_peak_delta` | 本次按压过程中的最大变化量 |
| `g_app_debug_light_threshold` | 轻压差值阈值，默认 120 |
| `g_app_debug_heavy_threshold` | 重压差值阈值，默认 500 |
| `g_app_debug_release_threshold` | 释放差值阈值，默认比轻压阈值低一点 |
| `g_app_debug_pressure_state` | 压力状态：0 释放，1 候选判断，2 已触发 |
| `g_app_debug_alarm_level` | 报警等级：0 无，1 轻压，2 重压 |
| `g_app_debug_sample_count` | 采样次数，用来确认程序正在运行 |

## 3. 上电校准时要注意

程序启动后会自动采样一小段时间作为空闲基准。

所以：

- 上电或复位后的前 1 秒，不要按压力传感器。
- 如果上电时压着传感器，程序会把“被压住的值”当成空闲基准，后面就不好触发。
- 如果调试时发现基准值不对，松开传感器后按复位键重新启动。

## 4. 怎么记录压力值

进入 Keil Debug 后，打开 Watch 窗口，加入：

```c
g_app_debug_pressure_raw
g_app_debug_pressure_baseline
g_app_debug_pressure_delta
g_app_debug_pressure_peak_delta
```

然后记录三组值：

| 状态 | 需要看哪个值 |
| --- | --- |
| 不按 | `g_app_debug_pressure_raw` 应接近 `g_app_debug_pressure_baseline`，`delta` 应较小 |
| 轻压 | 记录 `g_app_debug_pressure_delta` |
| 重压 | 记录 `g_app_debug_pressure_peak_delta` 或 `g_app_debug_pressure_delta` |

例如你可能看到：

```text
空闲 raw：2057
baseline：2055
不按 delta：2
轻压 delta：180
重压 delta：760
```

这种情况下阈值可以设成：

```text
轻压阈值：100 - 150
重压阈值：450 - 600
```

## 5. 阈值怎么改

代码里的默认差值阈值在这里：

```text
20260510/Core/Src/app.c
```

当前默认值：

```c
#define APP_LIGHT_THRESHOLD_DEFAULT   120U
#define APP_HEAVY_THRESHOLD_DEFAULT   500U
```

调试时可以先在 Keil Watch 里临时改：

```c
g_app_debug_light_threshold
g_app_debug_heavy_threshold
```

如果轻压不亮，就降低 `g_app_debug_light_threshold`。

如果轻轻碰一下就亮，就提高 `g_app_debug_light_threshold`。

如果重压不红，就降低 `g_app_debug_heavy_threshold`。

如果轻压就红，就提高 `g_app_debug_heavy_threshold`。

确认稳定后，再把最终数值写回 `app.c`，然后重新 Build 和 Download。

## 6. 重压一定经过轻压怎么办

线性传感器从空闲到重压一定会经过轻压区间。

现在代码保留了一个短暂判断窗口：

```c
#define APP_DECISION_WINDOW_MS        160U
```

逻辑是：

1. 第一次超过轻压阈值时，不立刻亮绿灯。
2. 先等约 160ms。
3. 这段时间如果峰值达到重压阈值，直接亮红灯。
4. 如果没有达到重压阈值，才亮绿灯。

如果你慢慢加力，先绿再红是正常的；如果你快速重压，会更容易直接红。

## 7. 还要弯曲弹一下才亮怎么办

先看 `g_app_debug_pressure_delta`：

- 如果弹一下时 delta 很大，正常按压 delta 很小，说明机械受力方式不稳定，压力没有压到有效区域。
- 如果正常按压 delta 也有变化，只是低于阈值，说明阈值需要调低。
- 如果 raw 一直在 2057 附近几乎不变，说明传感器接线、供电、分压或调理模块输出可能有问题。

硬件优先检查：

1. PA0 输入电压必须在 `0-3.3V`。
2. 压力模块、STM32、下载器必须共地。
3. 如果是 FSR，必须有合适的分压电阻或调理模块。
4. 压力要稳定作用在传感器有效区域，不要只靠弯曲边缘。
5. 用万用表量 PA0 对 GND 的电压，按压时应有稳定变化。
