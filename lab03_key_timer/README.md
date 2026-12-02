# 实验 3：按键中断与定时器周期控制

> 姓名：**周靖坪**
> 班级：**24电信一班**
> 学号：**2411020043**

## 一、实验内容

用 STM32F407 的 **EXTI0 外部中断** 捕获 K1 按键，用 **TIM6 定时器中断** 产生 1 ms 系统节拍：

- 复位后 L7（PF6）常亮；
- 按一次 K1 进入闪烁模式（约 1 s 一个完整周期），再按一次恢复常亮；
- 主循环中完成按键消抖（连续 20 个 1 ms 采样）、长按锁定与闪烁节拍计算。

可通过修改 `LAB3_PROFILE` 或下载脚本切换三种版本：

| 版本 | TIM6 ARR | 每个计数 | 半周期 | 完整闪烁周期 |
| --- | --- | --- | --- | --- |
| 基础版（`下载.cmd`） | 999 | 1 ms | 500 ms | 1 s |
| ARR 验证版（`下载_ARR1999.cmd`） | 1999 | 2 ms | 1 s | 2 s |
| 快速版（`下载_400ms.cmd`） | 999 | 1 ms | 200 ms | 400 ms |

## 二、硬件连接

| 器件 | 引脚 | 说明 |
| --- | --- | --- |
| K1 按键 | PE0 | 上拉输入，按下接地，EXTI0 下降沿触发 |
| L7 LED | PF6 | 推挽输出，低电平点亮 |
| 系统时钟 | HSE 8 MHz → PLL | 168 MHz；APB1 42 MHz，TIM6 输入时钟 84 MHz |

## 三、程序结构

| 文件 | 作用 |
| --- | --- |
| `code/Core/Src/app.c` | EXTI 回调记录按键边沿、TIM6 回调累加 `app_ticks`、主循环消抖与闪烁控制 |
| `code/Core/Src/tim.c` | TIM6 配置：84 MHz / (83+1) = 1 MHz 计数，ARR=999 时 1 ms 更新中断 |
| `code/Core/Src/gpio.c` | PE0 上拉输入、PF6 推挽输出、EXTI0 配置 |
| `code/Core/Inc/app.h` | `LAB3_PROFILE` 版本选择：`BASELINE` / `ARR_TEST` / `FAST_BLINK` |
| `code/实验记录.md` | 实验过程记录、计算过程与思考题 |

## 四、构建与下载

- **STM32CubeIDE**：导入 `code/` 工程，直接 Build 并下载（默认基础版）；
- **Keil MDK**：打开 `code/MDK-ARM/Lab3.uvprojx`；
- **命令行**：`python build.py base` / `arr` / `fast`（需 arm-none-eabi-gcc）；
- **下载脚本**：`下载.cmd`、`下载_ARR1999.cmd`、`下载_400ms.cmd`（板载 CMSIS-DAP）。

## 五、实验现象

复位后 L7 常亮；按一次 K1 后 L7 开始按设定周期闪烁，再按一次恢复常亮；
正常连续按下/释放每次只切换一次，长按约 2 s 只触发一次，松开重按可再次切换。

| 图 3-1 复位常亮 | 图 3-2 按 K1 后闪烁 | 图 3-3 闪烁过程（1） |
| --- | --- | --- |
| ![图3-1 复位常亮](screenshots/screenshot_01.jpg) | ![图3-2 按K1闪烁](screenshots/screenshot_02.jpg) | ![图3-3 闪烁过程](screenshots/screenshot_03.jpg) |
| ![图3-4 闪烁过程](screenshots/screenshot_04.jpg) | ![图3-5 闪烁过程](screenshots/screenshot_05.jpg) | |


## 文件说明

| 目录/文件 | 说明 |
| --- | --- |
| `code/` | 完整 STM32CubeIDE 工程（含 `.ioc`、Keil 工程、构建脚本） |
| `report/实验报告.md` | 实验报告（含配置计算、思考题与验收记录） |
| `screenshots/` | 实验现象截图 |
