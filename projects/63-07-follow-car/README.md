# 63-07 · 跟随小车

跟随传感器驱动前进和转向。

**首次上电请固定车架，架空车轮并准备好独立断电。** 

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [follow](Drivers/BSP/follow/)、[led](Drivers/BSP/led/)、[motor](Drivers/BSP/motor/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
