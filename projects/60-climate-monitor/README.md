# 60 · 温湿度上报终端

DHT11 采样，通过 ESP8266 向 OneNET 上报。

请先查看[联网设置](../../README.md#network)。[配置模板](Users/project_config.h)只含占位值。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [dht11](Drivers/BSP/dht11/)、[esp8266](Drivers/BSP/esp8266/)、[led](Drivers/BSP/led/)、[onenet](Drivers/BSP/onenet/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
