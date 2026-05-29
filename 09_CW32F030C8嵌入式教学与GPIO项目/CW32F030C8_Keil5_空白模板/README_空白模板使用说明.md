# CW32F030C8 Keil5 空白模板使用说明

打开 `CW32F030C8_Blank_Template.uvprojx`，在 `USER\MAIN.c` 中写用户代码。

模板已包含：

- `Libraries\inc`：CW32F030 头文件
- `Libraries\src`：CW32F030 外设库源文件
- `USER\startup_cw32f030.s`：启动文件
- `USER\interrupts_cw32f030.c/.h`：中断文件
- `USER\MAIN.c`：空白主程序

第一次使用时先在 Keil 中点击 `Rebuild`，确认可以生成 `Objects\CW32F030C8_Blank_Template.hex`。

