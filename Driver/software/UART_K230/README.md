# UART K230 驱动使用指南

## 概述

UART_K230驱动专门用于MSPM0G3507微控制器与K230开发板之间的串口通信。该驱动基于系统配置的UART3接口，提供了完整的数据收发功能，特别优化了接收功能以适应K230的数据传输需求。

## 特性

- **高效接收**：1024字节的接收缓冲区，适合K230数据量
- **行模式支持**：256字节行缓冲区，便于处理K230命令
- **中断驱动**：支持接收中断，实时响应K230数据
- **回调机制**：支持数据和行接收回调函数
- **缓冲管理**：环形缓冲区实现，避免数据丢失
- **超时控制**：接收操作支持超时机制

## 硬件配置

根据系统配置文件，K230 UART使用以下引脚：

- UART实例：UART3
- 波特率：115200
- RX引脚：GPIOB.13 (Pin 30)
- TX引脚：GPIOB.12 (Pin 29)

## 快速开始

### 1. 基本初始化

```c
#include "Driver/software/UART_K230/UART_K230.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化K230 UART驱动
    UART_K230_Status_t status = UART_K230_InitDefault();
    if (status != UART_K230_STATUS_SUCCESS) {
        // 处理初始化错误
        while(1);
    }
    
    while(1) {
        // 主循环
    }
}
```

### 2. 接收K230数据

#### 方法1：轮询接收

```c
void receiveK230Data(void)
{
    char line[256];
    UART_K230_Status_t status;
    
    // 接收一行数据（等待1000ms）
    status = UART_K230_DefaultReceiveLine(line, sizeof(line), 1000);
    if (status == UART_K230_STATUS_SUCCESS) {
        // 处理接收到的K230数据
        processK230Command(line);
    }
}
```

#### 方法2：检查是否有数据

```c
void checkK230Data(void)
{
    if (UART_K230_DefaultIsLineReady()) {
        char line[256];
        UART_K230_DefaultReceiveLine(line, sizeof(line), 0);
        
        // 处理K230命令
        processK230Command(line);
    }
}
```

#### 方法3：使用回调函数

```c
// 数据接收回调
void onK230DataReceived(const uint8_t *data, uint16_t length)
{
    // 处理接收到的原始数据
    for(uint16_t i = 0; i < length; i++) {
        printf("Received: 0x%02X\n", data[i]);
    }
}

// 行接收回调
void onK230LineReceived(const char *line)
{
    printf("K230 Line: %s\n", line);
    
    // 根据接收的命令做相应处理
    if (strstr(line, "start") != NULL) {
        // 处理start命令
    } else if (strstr(line, "stop") != NULL) {
        // 处理stop命令
    }
}

void setupK230Callbacks(void)
{
    // 设置回调函数
    UART_K230_DefaultSetDataCallback(onK230DataReceived);
    UART_K230_DefaultSetLineCallback(onK230LineReceived);
}
```

### 3. 发送数据到K230

```c
void sendToK230(void)
{
    // 发送字符串
    UART_K230_DefaultSendString("Hello K230!");
    
    // 发送一行（自动添加\r\n）
    UART_K230_DefaultSendLine("status request");
    
    // 格式化发送
    int temperature = 25;
    UART_K230_DefaultPrintf("temp:%d\n", temperature);
}
```

## 高级使用

### 1. 自定义配置

```c
UART_K230_Handle_t myK230Handle;

void initCustomK230(void)
{
    UART_K230_Config_t config = {
        .baudRate = 115200,
        .enableTxInterrupt = true,   // 启用发送中断
        .enableRxInterrupt = true,   // 启用接收中断
        .enableLineMode = true,      // 启用行模式
        .lineTerminator = '\n'       // 行结束符
    };
    
    UART_K230_Init(&myK230Handle, &config);
}
```

### 2. 原始数据接收

```c
void receiveRawData(void)
{
    uint8_t buffer[100];
    uint16_t received = 0;
    
    // 接收原始字节数据
    UART_K230_Status_t status = UART_K230_ReceiveData(&myK230Handle, 
                                                       buffer, 
                                                       sizeof(buffer), 
                                                       &received, 
                                                       500); // 500ms超时
    
    if (status == UART_K230_STATUS_SUCCESS && received > 0) {
        // 处理接收到的数据
        processRawData(buffer, received);
    }
}
```

### 3. 缓冲区管理

```c
void manageBuffers(void)
{
    // 检查接收缓冲区数据量
    uint16_t dataCount = UART_K230_DefaultGetRxDataCount();
    printf("Buffer has %d bytes\n", dataCount);
    
    // 如果数据太多，清空缓冲区
    if (dataCount > 800) {
        UART_K230_FlushRxBuffer(&myK230Handle);
    }
}
```

## 中断处理

在主程序的中断处理函数中调用驱动的中断处理函数：

```c
void UART3_IRQHandler(void)
{
    // 使用默认句柄
    UART_K230_IRQHandler(&g_defaultK230);
    
    // 或使用自定义句柄
    // UART_K230_IRQHandler(&myK230Handle);
}
```

## 实际应用示例

### K230图像识别结果接收

```c
void processK230ImageResult(void)
{
    char result[256];
    
    // 等待K230发送识别结果
    if (UART_K230_DefaultReceiveLine(result, sizeof(result), 5000) == UART_K230_STATUS_SUCCESS) {
        
        // 解析K230发送的JSON格式结果
        if (strstr(result, "\"object\":") != NULL) {
            // 提取识别到的物体信息
            char *object = strstr(result, "\"object\":\"") + 10;
            char *end = strchr(object, '"');
            if (end) {
                *end = '\0';
                printf("K230 detected: %s\n", object);
                
                // 根据识别结果控制小车动作
                if (strcmp(object, "person") == 0) {
                    stopMotor();
                } else if (strcmp(object, "obstacle") == 0) {
                    avoidObstacle();
                }
            }
        }
    }
}
```

### K230命令交互

```c
void handleK230Commands(void)
{
    static char commandBuffer[100];
    static uint8_t bufferPos = 0;
    
    // 逐字符接收构建命令
    uint8_t data;
    while (UART_K230_ReceiveByte(&g_defaultK230, &data) == UART_K230_STATUS_SUCCESS) {
        if (data == '\n' || data == '\r') {
            // 命令结束，处理命令
            commandBuffer[bufferPos] = '\0';
            
            if (strcmp(commandBuffer, "get_status") == 0) {
                UART_K230_DefaultSendLine("status:running");
            } else if (strcmp(commandBuffer, "get_sensor") == 0) {
                UART_K230_DefaultPrintf("sensors:{\"temp\":%d,\"hum\":%d}\n", getTemperature(), getHumidity());
            }
            
            bufferPos = 0;
        } else if (bufferPos < sizeof(commandBuffer) - 1) {
            commandBuffer[bufferPos++] = data;
        }
    }
}
```

## 错误处理

```c
void handleK230Errors(void)
{
    UART_K230_Status_t status;
    char line[256];
    
    status = UART_K230_DefaultReceiveLine(line, sizeof(line), 1000);
    
    switch (status) {
        case UART_K230_STATUS_SUCCESS:
            // 成功接收
            break;
            
        case UART_K230_STATUS_TIMEOUT:
            printf("K230 communication timeout\n");
            // 可能需要重新初始化或检查连接
            break;
            
        case UART_K230_STATUS_BUFFER_FULL:
            printf("K230 buffer full, flushing...\n");
            UART_K230_FlushRxBuffer(&g_defaultK230);
            break;
            
        case UART_K230_STATUS_ERROR:
            printf("K230 communication error\n");
            // 重新初始化
            UART_K230_InitDefault();
            break;
            
        default:
            break;
    }
}
```

## 注意事项

1. **中断优先级**：确保UART3中断优先级设置合适，不要被其他高优先级中断长时间阻塞
2. **缓冲区溢出**：如果K230发送数据速度很快，需要及时处理接收缓冲区的数据
3. **电源管理**：如果使用低功耗模式，注意UART外设的时钟管理
4. **波特率匹配**：确保K230端的波特率设置为115200
5. **数据格式**：建议使用标准的文本格式（如JSON）进行数据交换

## API参考

详细的API说明请参考头文件 `UART_K230.h` 中的函数注释。

## 测试建议

```c
void testK230Communication(void)
{
    // 发送测试命令
    UART_K230_DefaultSendLine("test");
    
    // 等待回应
    char response[64];
    if (UART_K230_DefaultReceiveLine(response, sizeof(response), 2000) == UART_K230_STATUS_SUCCESS) {
        printf("K230 response: %s\n", response);
    } else {
        printf("K230 not responding\n");
    }
}
``` 