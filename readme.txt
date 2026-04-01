UART Timer Print Demo для GD32F330
===================================

项目说明：
这个demo工程展示了如何使用GD32F330微控制器通过串口定时打印信息。

功能特性：
1. UART0通信 (波特率: 115200 baud)
   - TX: PA9
   - RX: PA10

2. TIMER2定时功能 (1ms定时中断)
   - 提供精确的毫秒级计时
   - 用于实现周期性打印

3. SysTick系统滴答
   - 用于毫秒级延时函数

硬件连接：
- UART0: PA9 (TX) → USB转串口模块TX
- UART0: PA10 (RX) → USB转串口模块RX
- GND → USB转串口模块GND
- 3.3V → 可选供电

串口配置：
- 波特率: 115200
- 数据位: 8
- 停止位: 1
- 校验位: 无
- 流控: 无

打印内容：
- 每1秒打印一次计数信息
- 每5秒打印一个标记信息
- 每10秒打印一个标记信息

使用方法：
1. 使用Keil MDK-ARM打开GD32330C_START.uvprojx项目文件
2. 编译项目
3. 通过Keil调试器或ISP工具烧写程序到GD32F330
4. 使用串口助手(如PuTTY、SerialPort等)连接到COM口
5. 观察串口输出的定时打印信息

编译配置：
- 目标器件: GD32F330RB
- 优化级别: O2
- 浮点运算: Soft ABI

文件结构：
- main.c           - 主程序入口
- uart.c/uart.h    - UART驱动模块 (包含printf功能)
- timer.c/timer.h  - TIMER2定时模块
- systick.c/systick.h - 系统滴答延时模块
- gd32f3x0_it.c/h  - 中断处理
- gd32f3x0_libopt.h - 库配置

注意事项：
1. 系统主频: 108MHz
2. timer_ms_counter是全局计时器，在每毫秒递增
3. uart_printf功能类似于标准printf，缓冲区为256字节
4. 可根据需要修改print_interval来改变打印间隔

扩展功能建议：
1. 添加其他传感器数据输出
2. 实现UART接收命令控制LED
3. 添加数据日志记录
4. 实现多个定时器用于不同周期的任务
