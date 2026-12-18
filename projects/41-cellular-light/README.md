# 41 · 4G 远程灯控

E840 模块接收命令并切换灯光。

接收大写 `ON` 和 `OFF` 控制指令。使用隔离的测试环境，确认模块串口和网络设置。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [e840](Drivers/BSP/e840/)、[led](Drivers/BSP/led/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
