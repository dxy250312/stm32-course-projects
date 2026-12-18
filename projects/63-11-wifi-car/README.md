# 63-11 · Wi-Fi 遥控小车

TCP 遥控与速度反馈。

**首次上电请固定车架，架空车轮并准备好独立断电。** 这个版本在初始化完成后直接调用 `motor_go_forward()`。

请先查看[联网设置](../../README.md#network)。[配置模板](Users/project_config.h)只含占位值。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [bluetooth](Drivers/BSP/bluetooth/)、[esp8266](Drivers/BSP/esp8266/)、[led](Drivers/BSP/led/)、[motor](Drivers/BSP/motor/)、[oled](Drivers/BSP/oled/)、[speed](Drivers/BSP/speed/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
