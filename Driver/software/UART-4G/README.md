# UART-4G 驱动模块使用指南

## 1. 概述

本驱动模块专为与4G/GPS二合一模块进行通信而设计，模块通过UART接口与主控连接。

- **4G功能**：模块作为DTU（数据透传单元）使用。本驱动提供 `UART_4G_SendString` 函数，可直接发送数据。上层应用（如OneNet数据封装库）可调用此函数发送符合云平台协议的JSON数据包。
- **GPS功能**：模块通过UART自动上报GPS数据。本驱动在后台通过中断接收并解析GPS数据。数据格式假定为 `经度_纬度`，并以换行符 `\n` 结尾 (例如: `108.8047_37.61718\n`)。

## 2. 文件结构

- `UART_4G.h`: 头文件，定义了API函数和GPS数据结构。
- `UART_4G.c`: 源文件，实现了驱动的具体功能和中断处理逻辑。

## 3. API函数

### `void UART_4G_Init(void)`

- **功能**：初始化4G/GPS驱动。
- **使用**：在系统初始化时调用一次。

### `void UART_4G_SendString(const char *str)`

- **功能**：通过4G模块发送一个字符串。
- **参数**：
  - `str`: 指向要发送的C风格字符串的指针。
- **使用**：此函数主要用作OneNet等应用层的回调函数，用于发送数据到云平台。

### `bool UART_4G_IsNewGPSDataReady(void)`

- **功能**：检查是否有新的、未读取的GPS数据。
- **返回**：`true` 表示有新数据，`false` 表示没有。

### `GPS_Data_t UART_4G_GetGPSData(void)`

- **功能**：获取最新的GPS数据。调用此函数后，"新数据"标志位会被清除。
- **返回**：`GPS_Data_t` 结构体，包含 `longitude` (经度) 和 `latitude` (纬度)。

### `void UART_4G_IRQHandler(void)`

- **功能**：UART中断处理函数，由 `UART2_IRQHandler` 调用。此函数负责从硬件读取数据并送入内部缓冲区进行解析。该函数为库内部使用，用户通常无需直接调用。

## 4. 集成方法

1.  **包含头文件**: 在你的应用代码中 (如 `empty.c`)，包含本驱动的头文件：
    ```c
    #include "Driver/software/UART-4G/UART_4G.h"
    ```
2.  **初始化**: 在系统初始化函数中，调用 `UART_4G_Init()`。
    ```c
    // system_init() in empty.c
    UART_4G_Init();
    ```
3.  **设置发送回调**: 如果使用OneNet数据封装库，请将 `UART_4G_SendString` 设置为发送回调函数。
    ```c
    // system_init() in empty.c
    OneNet_SetSendCallback(UART_4G_SendString);
    ```
4.  **实现中断服务程序**: 在 `empty.c` 或其他地方，确保 `UART2_IRQHandler` 调用了本驱动提供的中断处理函数。
    ```c
    // empty.c
    void UART2_IRQHandler(void)
    {
        switch (DL_UART_Main_getPendingInterrupt(UART_4G_GPS_INST)) {
            case DL_UART_MAIN_IIDX_RX:
                UART_4G_IRQHandler();
                break;
            default:
                break;
        }
    }
    ```
5.  **读取数据**: 在主循环中，定期检查并读取GPS数据。
    ```c
    // main() loop
    if (UART_4G_IsNewGPSDataReady()) {
        GPS_Data_t gps_coords = UART_4G_GetGPSData();
        // ... 使用 gps_coords.longitude 和 gps_coords.latitude ...
    }
    ``` 