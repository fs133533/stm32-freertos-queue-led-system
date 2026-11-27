# STM32 FreeRTOS LED Controller

基于 STM32F103C8T6 + FreeRTOS 的分层架构 RGB LED 控制系统。

## 项目简介

通过串口命令或按键控制 4 路 LED（红/蓝/绿/白），支持常亮、呼吸、闪烁、熄灭四种模式。采用分层架构设计，任务间通过两级队列通信。

## 架构设计

串口中断 → Protocol.c（状态机解析协议帧）
              ↓ 解析后的命令
         CommandQueue（队列）
              ↓
         CommandTask.c（按键消抖 + 系统状态管理 + 命令转发）
              ↓
         LEDQueue（队列）
              ↓
         LEDTask.c（4 路 PWM 控制）

分层说明 ：

- 协议层 ：状态机解析`AA [color] [mode] 55` 帧
- 命令层 ：按键消抖、系统 ON/OFF 状态管理、命令转发
- 执行层 ：4 路独立 PWM 输出，呼吸灯用 sin 函数
## 技术栈
- 主控 ：STM32F103C8T6
- RTOS ：FreeRTOS
- 外设 ：TIM2（4 路 PWM）、USART1、GPIO
- 工具链 ：CMake + Ninja + arm-none-eabi-gcc
## 核心功能
功能	实现方式
协议解析	状态机（WAIT_HEADER → GET_COLOR → GET_MODE → WAIT_TAIL）
任务通信	两级队列（CommandQueue → LEDQueue）
按键消抖	vTaskDelay 10ms 二次确认
PWM 控制	4 路独立通道，支持常亮/呼吸/闪烁/熄灭
呼吸灯	sin 函数生成呼吸曲线

## 协议格式
帧结构 ：`AA [color] [mode] 55`

字段	取值	含义
color	01/02/03/04	红/蓝/白/绿
mode	01/02/03/04	常亮/呼吸/闪烁/熄灭

示例 ：`AA 01 02 55` = 红色 LED 呼吸模式

## 如何编译

mkdir build
cd build
cmake ..
ninja

生成`.elf` 文件，用 ST-Link 烧录到 STM32F103C8T6。

## 项目结构

P3QueueDemo/
├── Core/
│   ├── Inc/          # 头文件
│   └── Src/          # 源文件
│       ├── Protocol.c      # 协议解析
│       ├── CommandTask.c   # 命令任务
│       └── LEDTask.c       # LED 控制
├── Drivers/          # HAL 库
├── Middlewares/      # FreeRTOS
└── CMakeLists.txt    # 构建配置

## 作者
FS133533
