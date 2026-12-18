# 35 · 蓝牙遥控插座

蓝牙串口控制继电器，先用低压负载测试。

蓝牙串口为 115200 波特，接收小写 `on` 和 `off`。仅用安全低压负载测试继电器，勿直接接入市电。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [bluetooth](Drivers/BSP/bluetooth/)、[led](Drivers/BSP/led/)、[plugin](Drivers/BSP/plugin/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
