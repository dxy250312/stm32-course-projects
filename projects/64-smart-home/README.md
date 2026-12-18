# 64 · 智能家居控制器

门禁、传感器、风扇、语音与 OneNET 联动。

门禁部分使用明文 Flash 存储，仅供实验板学习。请使用虚构测试码，勿用于真实门锁。

请先查看[联网设置](../../README.md#network)。[配置模板](Users/project_config.h)只含占位值。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [adc](Drivers/BSP/adc/)、[beep](Drivers/BSP/beep/)、[bluetooth](Drivers/BSP/bluetooth/)、[dht11](Drivers/BSP/dht11/)、[esp8266](Drivers/BSP/esp8266/)、[fan](Drivers/BSP/fan/)、[keyboard](Drivers/BSP/keyboard/)、[led](Drivers/BSP/led/)、[lock](Drivers/BSP/lock/)、[oled](Drivers/BSP/oled/)、[onenet](Drivers/BSP/onenet/)、[password](Drivers/BSP/password/)、[pwm](Drivers/BSP/pwm/)、[tasks](Drivers/BSP/tasks/)、[timer](Drivers/BSP/timer/)、[voice](Drivers/BSP/voice/)、[w25q128](Drivers/BSP/w25q128/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
