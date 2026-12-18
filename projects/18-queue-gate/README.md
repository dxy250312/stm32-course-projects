# 18 · 排队控制系统

红外检测、门控、蜂鸣器和 LCD1602 显示。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [beep](Drivers/BSP/beep/)、[exti](Drivers/BSP/exti/)、[gate](Drivers/BSP/gate/)、[lcd1602](Drivers/BSP/lcd1602/)、[led](Drivers/BSP/led/)、[tasks](Drivers/BSP/tasks/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
