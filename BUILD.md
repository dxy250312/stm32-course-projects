# 编译检查

使用 Arm Compiler 5.06 update 6（build 750）的 armcc、armasm 和 armlink，按各 Keil 工程列出的源文件与头文件目录进行命令行编译和链接。目标为 Cortex-M3，使用 C99、MicroLIB、`-O0`、`STM32F103xB`、`USE_HAL_DRIVER`，Flash 64 KiB，RAM 20 KiB。以下为本次链接映射的数值，Keil 中不同优化配置可能得到不同结果。

24 个工程均完成编译和链接，未报告错误和警告。65 号验证时在仓库之外提供了对应的六个驱动文件。联网工程使用占位值。RAM 为静态读写数据与零初始化区之和。表中的检查不覆盖真实电路、电机方向、联网服务或传感器精度。

| 编号 | Keil 工程 | ROM（字节） | RAM（字节） | 构建情况 |
| --- | --- | ---: | ---: | --- |
| 10 | [电动车振动报警器](projects/10-ebike-alarm/Projects/MDK-ARM/stm32f103.uvprojx) | 5,252 | 1,256 | 通过 |
| 18 | [排队控制系统](projects/18-queue-gate/Projects/MDK-ARM/stm32f103.uvprojx) | 6,668 | 1,288 | 通过 |
| 28 | [感应开盖垃圾桶](projects/28-smart-bin/Projects/MDK-ARM/stm32f103.uvprojx) | 9,104 | 1,400 | 通过 |
| 35 | [蓝牙遥控插座](projects/35-bluetooth-outlet/Projects/MDK-ARM/stm32f103.uvprojx) | 9,076 | 1,448 | 通过 |
| 40 | [Wi-Fi 风扇](projects/40-wifi-fan/Projects/MDK-ARM/stm32f103.uvprojx) | 10,540 | 1,520 | 通过 |
| 41 | [4G 远程灯控](projects/41-cellular-light/Projects/MDK-ARM/stm32f103.uvprojx) | 9,208 | 1,520 | 通过 |
| 48 | [吸烟室通风控制](projects/48-ventilation/Projects/MDK-ARM/stm32f103.uvprojx) | 13,252 | 1,368 | 通过 |
| 52 | [矩阵键盘门禁](projects/52-keypad-lock/Projects/MDK-ARM/stm32f103.uvprojx) | 17,852 | 1,360 | 通过 |
| 56 | [实时时钟](projects/56-rtc-clock/Projects/MDK-ARM/stm32f103.uvprojx) | 18,316 | 1,272 | 通过 |
| 60 | [温湿度上报终端](projects/60-climate-monitor/Projects/MDK-ARM/stm32f103.uvprojx) | 9,700 | 2,960 | 通过 |
| 61 | [天气预报终端](projects/61-weather-station/Projects/MDK-ARM/stm32f103.uvprojx) | 24,584 | 6,696 | 通过 |
| 62 | [智能台灯](projects/62-desk-lamp/Projects/MDK-ARM/stm32f103.uvprojx) | 24,332 | 1,728 | 通过 |
| 63-02 | [串口遥控小车](projects/63-02-serial-car/Projects/MDK-ARM/stm32f103.uvprojx) | 9,332 | 1,448 | 通过 |
| 63-03 | [点动小车](projects/63-03-jog-car/Projects/MDK-ARM/stm32f103.uvprojx) | 9,448 | 1,448 | 通过 |
| 63-05 | [循迹小车](projects/63-05-line-car/Projects/MDK-ARM/stm32f103.uvprojx) | 5,692 | 1,248 | 通过 |
| 63-06 | [调速循迹小车](projects/63-06-pwm-line-car/Projects/MDK-ARM/stm32f103.uvprojx) | 6,908 | 1,320 | 通过 |
| 63-07 | [跟随小车](projects/63-07-follow-car/Projects/MDK-ARM/stm32f103.uvprojx) | 5,680 | 1,248 | 通过 |
| 63-08 | [避障小车](projects/63-08-avoidance-car/Projects/MDK-ARM/stm32f103.uvprojx) | 9,124 | 1,392 | 通过 |
| 63-09 | [测速小车](projects/63-09-speed-car/Projects/MDK-ARM/stm32f103.uvprojx) | 10,476 | 1,528 | 通过 |
| 63-10 | [蓝牙测速小车](projects/63-10-oled-car/Projects/MDK-ARM/stm32f103.uvprojx) | 18,472 | 1,552 | 通过 |
| 63-11 | [Wi-Fi 遥控小车](projects/63-11-wifi-car/Projects/MDK-ARM/stm32f103.uvprojx) | 19,620 | 1,616 | 通过 |
| 63-12 | [语音控制小车](projects/63-12-voice-car/Projects/MDK-ARM/stm32f103.uvprojx) | 9,760 | 1,416 | 通过 |
| 64 | [智能家居控制器](projects/64-smart-home/Projects/MDK-ARM/stm32f103.uvprojx) | 32,044 | 3,568 | 通过 |
| 65 | [PID 双轮平衡车](projects/65-pid-car/Projects/MDK-ARM/stm32f103.uvprojx) | 29,876 | 1,848 | 需外部驱动 |
