# Modbus RTU 从设备使用指南

## 概述

本项目实现了一个完整的 Modbus RTU 从设备功能，用于响应4G模块的数据采集请求。当4G模块发送如 `01 03 00 00 00 01 84 0A` 这样的请求帧时，单片机会正确解析并返回对应的数据。

## 请求帧解析

你提到的十六进制序列 `01 03 00 00 00 01 84 0A` 的含义：

- `01`: 从设备地址（地址1）
- `03`: 功能码（读取保持寄存器）
- `00 00`: 起始寄存器地址（地址0）
- `00 01`: 读取寄存器数量（1个寄存器）
- `84 0A`: CRC16校验码

## 响应帧格式

对于上述请求，单片机会返回如下格式的响应：

```
01 03 02 00 FF XX XX
```

其中：
- `01`: 从设备地址（回显）
- `03`: 功能码（回显）
- `02`: 数据字节数（2字节，因为1个寄存器=16位=2字节）
- `00 FF`: 寄存器数据（例如：温度值255，表示25.5°C）
- `XX XX`: CRC16校验码

## 实际示例

假设当前温度为25.5°C：

**请求帧**: `01 03 00 00 00 01 84 0A`
**响应帧**: `01 03 02 00 FF 79 84` （255=25.5°C×10，CRC=0x8479）

## 系统配置

### 1. 寄存器映射

| 寄存器地址 | 类型 | 描述 | 数据格式 |
|-----------|------|------|----------|
| 0 | 保持寄存器 | 温度值 | 实际温度×10 (如255=25.5°C) |
| 1-99 | 保持寄存器 | 预留 | 可自定义 |
| 0 | 输入寄存器 | 温度值 | 同保持寄存器 |
| 1-99 | 输入寄存器 | 预留 | 可自定义 |

### 2. 从设备地址

默认从设备地址为 `0x01`，可在 `modbus_rtu.h` 中修改：

```c
#define MODBUS_SLAVE_ADDRESS    0x01
```

### 3. 支持的功能码

- `0x01`: 读线圈状态
- `0x02`: 读离散输入状态  
- `0x03`: 读保持寄存器 ⭐（主要使用）
- `0x04`: 读输入寄存器
- `0x05`: 写单个线圈
- `0x06`: 写单个寄存器

## 代码集成

### 1. 包含头文件

```c
#include "Driver/software/ModbusRTU/modbus_rtu.h"
```

### 2. 声明全局句柄

```c
extern ModbusRTU_Handle_t g_modbus_handle;
```

### 3. 初始化

```c
// 初始化Modbus RTU从设备
ModbusStatus_t status = ModbusRTU_Init(&g_modbus_handle, &uart_handle, MODBUS_SLAVE_ADDRESS);
if (status != MODBUS_STATUS_OK) {
    // 处理初始化失败
}
```

### 4. 主循环处理

```c
while (1) {
    // 处理接收到的数据
    uint8_t received_byte;
    while (UART_ReceiveByte(&received_byte) == SUCCESS) {
        ModbusRTU_ProcessReceivedChar(&g_modbus_handle, received_byte);
    }
    
    // 处理完整帧
    ModbusRTU_Process(&g_modbus_handle);
    
    // 更新温度数据
    ModbusRTU_SetTemperature(&g_modbus_handle, (uint16_t)(temperature * 10));
}
```

## API 函数说明

### 核心函数

```c
// 初始化
ModbusStatus_t ModbusRTU_Init(ModbusRTU_Handle_t *handle, UART_4G_Handle_t *uart_handle, uint8_t slave_addr);

// 处理接收字符
ModbusStatus_t ModbusRTU_ProcessReceivedChar(ModbusRTU_Handle_t *handle, uint8_t ch);

// 处理完整帧
ModbusStatus_t ModbusRTU_Process(ModbusRTU_Handle_t *handle);
```

### 寄存器操作

```c
// 设置/获取保持寄存器
ModbusStatus_t ModbusRTU_SetHoldingRegister(ModbusRTU_Handle_t *handle, uint16_t addr, uint16_t value);
ModbusStatus_t ModbusRTU_GetHoldingRegister(ModbusRTU_Handle_t *handle, uint16_t addr, uint16_t *value);

// 设置/获取输入寄存器
ModbusStatus_t ModbusRTU_SetInputRegister(ModbusRTU_Handle_t *handle, uint16_t addr, uint16_t value);
ModbusStatus_t ModbusRTU_GetInputRegister(ModbusRTU_Handle_t *handle, uint16_t addr, uint16_t *value);
```

### 便利函数

```c
// 快速设置温度到寄存器0
ModbusStatus_t ModbusRTU_SetTemperature(ModbusRTU_Handle_t *handle, uint16_t temperature);

// 快速获取温度从寄存器0
ModbusStatus_t ModbusRTU_GetTemperature(ModbusRTU_Handle_t *handle, uint16_t *temperature);
```

## 测试方法

### 1. 串口测试工具

使用串口调试助手发送十六进制数据：

```
发送: 01 03 00 00 00 01 84 0A
期望接收: 01 03 02 00 FF 79 84
```

### 2. Modbus调试工具

使用专业的Modbus调试工具，配置为：
- 协议：Modbus RTU
- 从设备地址：1
- 功能码：03
- 起始地址：0
- 寄存器数量：1

### 3. 4G模块配置

在4G模块的配置软件中：
- 从机地址：1
- 功能码：03
- 寄存器地址：0
- 格式：uint16_t
- 顺序：AB（大端）
- 倍率：0.1（因为数据扩大了10倍）

## 故障排除

### 1. 无响应

- 检查从设备地址是否匹配
- 检查UART波特率配置
- 检查CRC校验是否正确

### 2. CRC错误

- 确认使用正确的CRC16多项式（0xA001）
- 检查字节序（小端序）
- 验证计算算法

### 3. 数据错误

- 确认寄存器地址范围
- 检查数据格式和倍率
- 验证字节顺序

## 扩展功能

### 1. 添加更多寄存器

```c
// 湿度传感器（寄存器1）
ModbusRTU_SetHoldingRegister(&g_modbus_handle, 1, humidity_value);

// 压力传感器（寄存器2）
ModbusRTU_SetHoldingRegister(&g_modbus_handle, 2, pressure_value);
```

### 2. 自定义功能码

可以在 `ModbusRTU_ParseFrame()` 函数中添加自定义功能码处理。

### 3. 错误处理

实现自定义的错误处理和日志记录功能。

## 性能优化

1. **中断处理**: 可以将字符接收放在UART中断中处理
2. **缓冲区优化**: 根据实际需求调整缓冲区大小
3. **帧间隔优化**: 根据波特率调整帧间隔时间

## 总结

这个Modbus RTU实现提供了完整的从设备功能，能够正确响应4G模块的数据采集请求。通过简单的API调用，你可以轻松地更新传感器数据并响应主设备的查询。 