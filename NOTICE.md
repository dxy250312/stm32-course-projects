# 来源、改动与许可

`projects/` 下的应用来自 STM32F103 HAL 课程配套源码。目录沿用课程编号，63 号的子编号表示智能小车的不同功能版本。原有署名和第三方版权声明保留。课程材料未附统一的开源许可证，公开展示不等同于对课程代码重新授权，后续使用和再分发请按原权利人的授权办理。

## 主要整理工作

- 按功能拆分项目入口，共享相同的 HAL 和 CMSIS 依赖。工程启动文件与 STM32F103xB 目标匹配。10 号保留独立的中断优先级分组，61 号为 cJSON 保留较大的堆空间。
- 移除本机用户状态、构建文件和联网凭据，改为独立的本地配置。清理含敏感数据的串口打印，调整门禁输入边界和显示，修正部分编译器字符集提示。
- 65 号保留应用和板级适配代码，外部 InvenSense 驱动须自行按许可获取。

## 组件

| 组件 | 许可与声明 |
| --- | --- |
| Arm CMSIS | [Apache 2.0](shared/Drivers/CMSIS/LICENSE.txt) |
| ST STM32F1 CMSIS Device 与启动文件 | [组件说明](shared/Drivers/CMSIS/Device/ST/STM32F1xx/LICENSE.txt) |
| ST STM32F1 HAL | [组件说明](shared/Drivers/STM32F1xx_HAL_Driver/LICENSE.txt) 和 [BSD 三条款许可](shared/Drivers/STM32F1xx_HAL_Driver/BSD-3-Clause.txt) |
| 天气终端使用的 cJSON | [MIT](projects/61-weather-station/Drivers/BSP/cJSON/LICENSE) |

本次新增的项目索引、编译记录、配置模板和独立适配代码适用 [MIT 许可](LICENSES/MIT.txt)。此许可不改变课程原代码或第三方组件的许可。
