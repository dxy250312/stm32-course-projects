# STM32F103 课程项目合集

我在学习 STM32 HAL 期间整理的 24 个应用工程，涵盖传感器、自动控制、联网终端和智能小车。按课程原编号排列。相同底盘的功能版本各自保留一个 Keil 工程。我的基础 HAL 封装练习另见 [stm32-hal-learning](https://github.com/dxy250312/stm32-hal-learning)。

## 快速开始

1. 下载或克隆完整仓库。各工程从 `shared/Drivers` 引用公共文件，单独复制项目文件夹会缺少依赖。
2. 安装 Keil MDK 5、Arm Compiler 5 和 STM32F1xx_DFP。选择下表的项目，打开其中的 `Projects/MDK-ARM/stm32f103.uvprojx`。目标芯片为 STM32F103C8，工程配置使用 8 MHz 外部晶振。
3. 选择 Rebuild。23 个工程已包含构建所需的源码，65 号需补充运动驱动。联网工程可先用占位值编译，实测前必须配置模块和服务。
4. 从 `Users/main.c` 查看启动流程，在 `Drivers/BSP` 核对引脚和有效电平。先断开执行器供电，确认输出状态后再接低压负载。

**安全提示**　63-09、63-10 和 63-11 在初始化后直接启动电机。调试小车时架空车轮并准备独立断电。继电器只接安全低压测试负载。门禁、报警和环境控制为课程实验，不能替代正式安全系统。

[编译与内存占用](BUILD.md) · [来源及许可](NOTICE.md)

## 控制与物联网

| 编号 | 工程 | 主要功能 | 准备工作 |
| --- | --- | --- | --- |
| 10 | [电动车振动报警器](projects/10-ebike-alarm/) | 按键布防，振动中断触发报警输出 | 可直接编译 |
| 18 | [排队控制系统](projects/18-queue-gate/) | 红外检测、门控、蜂鸣器和 LCD1602 显示 | 可直接编译 |
| 28 | [感应开盖垃圾桶](projects/28-smart-bin/) | 超声波测距和舵机联动开合盖 | 可直接编译 |
| 35 | [蓝牙遥控插座](projects/35-bluetooth-outlet/) | 蓝牙串口控制继电器，先用低压负载测试 | 可直接编译 |
| 40 | [Wi-Fi 风扇](projects/40-wifi-fan/) | ESP8266 接收 TCP 控制命令 | [联网设置](#network) |
| 41 | [4G 远程灯控](projects/41-cellular-light/) | E840 模块接收命令并切换灯光 | 可直接编译 |
| 48 | [吸烟室通风控制](projects/48-ventilation/) | ADC 与 DMA 采样，联动风扇、蜂鸣器和显示屏 | 可直接编译 |
| 52 | [矩阵键盘门禁](projects/52-keypad-lock/) | 键盘输入、密码校验、外部 Flash 和 OLED | 可直接编译 |
| 56 | [实时时钟](projects/56-rtc-clock/) | RTC 计时、按键设置和 OLED 显示 | 可直接编译 |
| 60 | [温湿度上报终端](projects/60-climate-monitor/) | DHT11 采样，通过 ESP8266 向 OneNET 上报 | [联网设置](#network) |
| 61 | [天气预报终端](projects/61-weather-station/) | 天气接口、cJSON 解析、OLED 显示和按键翻页 | [联网设置](#network) |
| 62 | [智能台灯](projects/62-desk-lamp/) | 光照与距离感知，按键和蓝牙控制 | 可直接编译 |
| 64 | [智能家居控制器](projects/64-smart-home/) | 门禁、传感器、风扇、语音与 OneNET 联动 | [联网设置](#network) |

## 智能小车与平衡车

| 编号 | 工程 | 主要功能 | 准备工作 |
| --- | --- | --- | --- |
| 63-02 | [串口遥控小车](projects/63-02-serial-car/) | 按接收的方向命令控制电机 | 可直接编译 |
| 63-03 | [点动小车](projects/63-03-jog-car/) | 按短时动作控制运动和停车 | 可直接编译 |
| 63-05 | [循迹小车](projects/63-05-line-car/) | 按循迹传感器状态修正方向 | 可直接编译 |
| 63-06 | [调速循迹小车](projects/63-06-pwm-line-car/) | 通过双侧 PWM 调整循迹速度 | 可直接编译 |
| 63-07 | [跟随小车](projects/63-07-follow-car/) | 跟随传感器驱动前进和转向 | 可直接编译 |
| 63-08 | [避障小车](projects/63-08-avoidance-car/) | 舵机转动测距探头，按距离选择方向 | 可直接编译 |
| 63-09 | [测速小车](projects/63-09-speed-car/) | 采集轮速并通过串口输出 | 可直接编译 |
| 63-10 | [蓝牙测速小车](projects/63-10-oled-car/) | OLED 显示轮速并通过蓝牙上报 | 可直接编译 |
| 63-11 | [Wi-Fi 遥控小车](projects/63-11-wifi-car/) | TCP 遥控与速度反馈 | [联网设置](#network) |
| 63-12 | [语音控制小车](projects/63-12-voice-car/) | 语音命令、跟随、循迹和避障模块 | 可直接编译 |
| 65 | [PID 双轮平衡车](projects/65-pid-car/) | 编码器、MPU6050、蓝牙和电机闭环控制，需外部运动驱动 | [补充驱动](#dmp) |

<a id="network"></a>
## 联网设置

40、60、61、63-11、64 的 `Users/project_config.h` 提供占位值。把该工程的占位宏复制到同目录新建的 `local_config.h`，替换为测试配置。在 Keil 的 C/C++ → Define 中保留原有宏并增加 `USE_LOCAL_CONFIG`。本地配置已列入 `.gitignore`。切勿提交真实密码、签名、令牌或编译后的固件。

| 工程 | 需填写的宏 |
| --- | --- |
| 全部联网项目 | `WIFI_SSID`、`WIFI_PWD` |
| 40、63-11 | `TCP_SERVER_IP` 和 `TCP_SERVER_PORT`，均使用字符串 |
| 60、64 | `PRODUCT_KEY`、`DEVICE_NAME`、`ONENET_EXPIRY` 和 `DEVICE_SECRET`。最后两项分别是字符串格式的到期时间戳及相对应的 URL 编码签名，勿填设备主密钥 |
| 61 | `WEATHER_KEY` 和 `WEATHER_LOCATION` |

示例沿用课程中的 TCP、MQTT 和天气接口，未提供传输加密或服务可用性保证。请在隔离的实验网络使用短期测试配置，确认当前平台地址、端口、鉴权规则和模块固件版本。41 号需独立配置 E840 模块。

<a id="dmp"></a>
## 65 号的外部驱动

课程版使用 InvenSense Motion Driver 的 STM32 移植版本。仓库不分发厂商 DMP 固件和驱动。在取得适用许可后，将相匹配的以下文件放入 `projects/65-pid-car/Drivers/BSP/mpu6050/`。

```text
dmpKey.h
dmpmap.h
inv_mpu.c
inv_mpu.h
inv_mpu_dmp_motion_driver.c
inv_mpu_dmp_motion_driver.h
```

`dmp_port.c` 提供时间回调声明并包含驱动实现。请勿再次把 `inv_mpu_dmp_motion_driver.c` 单独加入编译。若没有适配的运动驱动，可使用另一个独立项目 [STM32 双轮平衡小车](https://github.com/dxy250312/stm32-balance-car)，它直接读取 MPU6050 原始数据并使用卡尔曼滤波。
