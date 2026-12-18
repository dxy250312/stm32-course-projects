# 48 · 吸烟室通风控制

ADC 与 DMA 采样，联动风扇、蜂鸣器和显示屏。

只在安全的模拟输入条件下验证阈值和执行器，勿将实验设备用作消防或生命安全装置。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [adc](Drivers/BSP/adc/)、[beep](Drivers/BSP/beep/)、[fan](Drivers/BSP/fan/)、[key](Drivers/BSP/key/)、[lcd1602](Drivers/BSP/lcd1602/)、[led](Drivers/BSP/led/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
