# 65 · PID 双轮平衡车

编码器、MPU6050、蓝牙和电机闭环控制，需外部运动驱动。

**首次上电请固定车架，架空车轮并准备好独立断电。** 

编译前先按[外部依赖说明](../../README.md#dmp)补充 InvenSense 驱动。另有[独立卡尔曼滤波版](https://github.com/dxy250312/stm32-balance-car)，两者的接线和参数不能直接混用。

## 工程文件

请下载整个仓库，保留相对路径。用 Keil MDK 5 打开 [stm32f103.uvprojx](Projects/MDK-ARM/stm32f103.uvprojx)，选择 Rebuild。程序从 [main.c](Users/main.c) 启动。

板级模块包括 [bluetooth](Drivers/BSP/bluetooth/)、[control](Drivers/BSP/control/)、[encoder](Drivers/BSP/encoder/)、[led](Drivers/BSP/led/)、[motor](Drivers/BSP/motor/)、[mpu6050](Drivers/BSP/mpu6050/)。请按各模块源码中的引脚、时钟和有效电平配置核对实物。

[返回课程项目目录](../../README.md) · [编译记录](../../BUILD.md) · [来源及许可](../../NOTICE.md)
