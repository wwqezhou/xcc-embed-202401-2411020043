# 实验 4：串口上报与手机网页监测（ClockMonitor）

> 姓名：**周靖坪**
> 班级：**24电信一班**
> 学号：**2411020043**

## 一、实验内容

在 STM32F407 上实现环境监测与串口上报系统：

- 板载 **DHT11** 采集温湿度，LCD（ILI9341，FSMC）显示实时数据与软件时钟；
- **TIM6** 提供软件时钟，**TIM7** 驱动数码管扫描，按键可校时；
- **USART1**（PA9/PA10，115200 8N1）经板载 USB 串口桥向电脑发送文本行协议：
  `BOOT,STATION,2`、`ENV,<seq>,<t>,<h>,OK`、`ERR,DHT11,<code>`、`ACK,<n>`、`TIME,OK` / `TIME,INVALID`；
- 电脑端运行 Python **上位机**（HTTP 服务，端口 8765），网页每秒读取缓存数据，
  手机连同一 Wi-Fi 即可查看，并可通过网页按钮用电脑时间校准开发板。

## 二、目录结构

| 路径 | 内容 |
| --- | --- |
| `code/Core/` | 固件源码：`main.c`、`monitor.c`（串口业务）、`telemetry.c`（文本行上报）、`clock_protocol.c`（校时协议）、`sensor.c`/`dht_decode.c`（DHT11）、`display.c`/`panel.c`/`fonts`（LCD）、`tim.c`（TIM6/TIM7） |
| `code/上位机/` | 电脑端：`server.py`、`station/`（串口线程、HTTP 服务、页面）、测试与截图、README |
| `code/Tools/set_time.py` | 命令行校时工具 |
| `code/Tests/` | 固件主机测试（协议、组包、LCD 帧缓冲、DHT 调度等） |
| `code/Evidence/` | 构建与离线验证证据 |
| `report/实验报告.md` | 实验报告（协议设计、验收记录、排错记录） |
| `screenshots/` | 网页与 LCD 实测截图 |

## 三、运行步骤

1. 用 STM32CubeIDE 导入 `code/` 工程，Build 后用板载 CMSIS-DAP 下载；
2. 电脑安装 pyserial：`py -m pip install pyserial`；
3. 查看串口：`py code/上位机/server.py --list`，找到板载 USB 串口（如 COM9）；
4. 启动上位机：`py code/上位机/server.py --port COM9`；
5. 浏览器访问：本机 `http://127.0.0.1:8765/`，手机 `http://<电脑局域网IP>:8765/`；
6. 网页上点「使用上位机时间校准开发板」，收到 `TIME,OK` 后页面显示校时成功。

## 四、实验现象

网页实时显示温度、湿度、趋势曲线、采样序号与数据时效；LCD 同步显示时间与温湿度；
点击校时后开发板时钟与电脑时间一致。实板截图见 `screenshots/`：

| 网页（实板数据，含校时成功） | 开发板 LCD 与数码管显示 |
| --- | --- |
| ![web-real-2](screenshots/web-real-2.jpg) | ![lcd-real](screenshots/lcd-real.jpg) |
| 网页（手机端实板数据） | LCD 离线验证 |
| ![web-real](screenshots/web-real.png) | ![lcd-offline](screenshots/lcd-offline.png) |

## 文件说明

| 目录/文件 | 说明 |
| --- | --- |
| `code/` | 固件 + 上位机 + 测试 + 工具完整工程 |
| `report/实验报告.md` | 实验报告 |
| `screenshots/` | 实验现象截图 |
