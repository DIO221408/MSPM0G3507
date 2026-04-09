# UART通用通信模块使用指南

## 模块概述

UART通用通信模块提供标准的异步串行通信功能，支持中断驱动的收发操作、循环缓冲区管理和多种数据格式。该模块基于MSPM0G3507的UART外设设计，提供高效可靠的串行通信解决方案。

## 硬件规格

### UART特性
- **通信标准**: RS-232/TTL串行通信
- **数据位**: 5-8位可配置
- **停止位**: 1-2位可配置
- **校验位**: 无校验、奇校验、偶校验
- **流控制**: 无硬件流控制
- **最大波特率**: 1.5Mbps (MCLK/16)

### 缓冲区配置
- **发送缓冲区**: 256字节循环缓冲区
- **接收缓冲区**: 256字节循环缓冲区
- **FIFO支持**: 硬件16字节FIFO
- **中断驱动**: 支持发送和接收中断

## 引脚连接

### 连接表
| 功能 | MSPM0G3507引脚 | 配置 | 说明 |
|------|---------------|------|------|
| TX | UART_0_TX | 复用功能，推挽输出 | 数据发送 |
| RX | UART_0_RX | 复用功能，输入上拉 | 数据接收 |

### SysConfig配置

```c
// UART配置
UART Instance: UART_0
- RX Pin: 根据需要选择
- TX Pin: 根据需要选择
- Baud Rate: 115200 (推荐)
- Data Bits: 8
- Parity: None
- Stop Bits: 1
- Flow Control: None
- RX FIFO Threshold: RX_FIFO_THR_1_BYTE
- TX FIFO Threshold: TX_FIFO_THR_1_BYTE
```

## 数据结构

### 状态枚举

```c
typedef enum {
    UART_STATUS_SUCCESS = 0,    // 操作成功
    UART_STATUS_ERROR,          // 一般错误
    UART_STATUS_BUSY,           // 设备忙
    UART_STATUS_TIMEOUT,        // 超时
    UART_STATUS_BUFFER_FULL,    // 缓冲区满
    UART_STATUS_BUFFER_EMPTY    // 缓冲区空
} UART_Status_t;
```

### 配置结构体

```c
typedef struct {
    uint32_t baudRate;          // 波特率
    bool enableTxInterrupt;     // 发送中断使能
    bool enableRxInterrupt;     // 接收中断使能
    bool enableFIFO;            // FIFO使能
} UART_Config_t;
```

### 句柄结构体

```c
typedef struct {
    UART_Regs *instance;        // UART实例
    UART_TxBuffer_t txBuffer;   // 发送缓冲区
    UART_RxBuffer_t rxBuffer;   // 接收缓冲区
    volatile bool txBusy;       // 发送忙标志
    volatile bool rxBusy;       // 接收忙标志
} UART_Handle_t;
```

## API接口

### 初始化函数

```c
UART_Status_t UART_Init(UART_Handle_t *handle, const UART_Config_t *config);
```

**功能**: 初始化UART驱动
**参数**:
- `handle`: UART句柄指针
- `config`: 配置参数指针

**返回值**: 操作状态

**使用示例**:
```c
UART_Handle_t uart;
UART_Config_t config = {
    .baudRate = 115200,
    .enableTxInterrupt = true,
    .enableRxInterrupt = true,
    .enableFIFO = true
};

UART_Status_t status = UART_Init(&uart, &config);
if (status != UART_STATUS_SUCCESS) {
    // 处理初始化错误
}
```

### 数据发送函数

#### 发送单字节
```c
UART_Status_t UART_SendByte(UART_Handle_t *handle, uint8_t data);
```

#### 发送数据缓冲区
```c
UART_Status_t UART_SendData(UART_Handle_t *handle, const uint8_t *data, uint16_t length);
```

#### 发送字符串
```c
UART_Status_t UART_SendString(UART_Handle_t *handle, const char *str);
```

**使用示例**:
```c
// 发送单字节
UART_SendByte(&uart, 0x55);

// 发送数据数组
uint8_t data[] = {0x01, 0x02, 0x03, 0x04};
UART_SendData(&uart, data, sizeof(data));

// 发送字符串
UART_SendString(&uart, "Hello World\n");
```

### 数据接收函数

#### 接收单字节
```c
UART_Status_t UART_ReceiveByte(UART_Handle_t *handle, uint8_t *data);
```

#### 接收数据缓冲区
```c
UART_Status_t UART_ReceiveData(UART_Handle_t *handle, uint8_t *data, 
                               uint16_t length, uint16_t *receivedLength);
```

**使用示例**:
```c
uint8_t rxData;
uint8_t rxBuffer[64];
uint16_t receivedLen;

// 接收单字节
if (UART_ReceiveByte(&uart, &rxData) == UART_STATUS_SUCCESS) {
    printf("接收到: 0x%02X\n", rxData);
}

// 接收多字节
UART_Status_t status = UART_ReceiveData(&uart, rxBuffer, sizeof(rxBuffer), &receivedLen);
if (status == UART_STATUS_SUCCESS) {
    printf("接收到 %d 字节数据\n", receivedLen);
}
```

### 缓冲区管理函数

#### 获取数据数量和空闲空间
```c
uint16_t UART_GetRxDataCount(UART_Handle_t *handle);
uint16_t UART_GetTxFreeSpace(UART_Handle_t *handle);
```

#### 清空缓冲区
```c
void UART_FlushRxBuffer(UART_Handle_t *handle);
void UART_FlushTxBuffer(UART_Handle_t *handle);
```

**使用示例**:
```c
// 检查接收缓冲区
uint16_t rxCount = UART_GetRxDataCount(&uart);
if (rxCount > 0) {
    printf("缓冲区有 %d 字节待读取\n", rxCount);
}

// 检查发送缓冲区空闲空间
uint16_t txFree = UART_GetTxFreeSpace(&uart);
if (txFree < 10) {
    printf("发送缓冲区即将满\n");
}

// 清空接收缓冲区
UART_FlushRxBuffer(&uart);
```

### 中断处理函数

```c
void UART_IRQHandler(UART_Handle_t *handle);
```

**功能**: UART中断服务函数
**调用位置**: 在系统中断服务例程中调用

**使用示例**:
```c
void UART_0_IRQHandler(void)
{
    UART_IRQHandler(&uart);
}
```

### 便利函数

#### 默认UART操作
```c
UART_Status_t UART_InitDefault(void);
UART_Status_t UART_Printf(const char *str);
UART_Status_t UART_GetChar(uint8_t *data);
```

**使用示例**:
```c
// 初始化默认UART
UART_InitDefault();

// 使用默认UART发送
UART_Printf("系统启动完成\n");

// 使用默认UART接收
uint8_t ch;
if (UART_GetChar(&ch) == UART_STATUS_SUCCESS) {
    printf("接收到字符: %c\n", ch);
}
```

## 使用示例

### 基本收发示例

```c
#include "UART.h"
#include "ti_msp_dl_config.h"

UART_Handle_t uart;

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化UART
    UART_Config_t config = {
        .baudRate = 115200,
        .enableTxInterrupt = true,
        .enableRxInterrupt = true,
        .enableFIFO = true
    };
    
    UART_Init(&uart, &config);
    
    // 发送欢迎信息
    UART_SendString(&uart, "UART通信测试\n");
    
    while(1)
    {
        uint8_t rxData;
        
        // 检查是否有数据接收
        if (UART_ReceiveByte(&uart, &rxData) == UART_STATUS_SUCCESS) {
            // 回显接收到的数据
            UART_SendByte(&uart, rxData);
            
            // 如果收到回车，发送换行
            if (rxData == '\r') {
                UART_SendByte(&uart, '\n');
            }
        }
    }
}
```

### 数据包通信示例

```c
#define PACKET_HEADER  0xAA
#define PACKET_FOOTER  0x55
#define MAX_PACKET_SIZE 64

typedef struct {
    uint8_t header;
    uint8_t length;
    uint8_t data[MAX_PACKET_SIZE];
    uint8_t checksum;
    uint8_t footer;
} DataPacket_t;

// 发送数据包
UART_Status_t send_packet(UART_Handle_t *uart, const uint8_t *data, uint8_t length)
{
    DataPacket_t packet;
    packet.header = PACKET_HEADER;
    packet.length = length;
    memcpy(packet.data, data, length);
    
    // 计算校验和
    packet.checksum = 0;
    for (int i = 0; i < length; i++) {
        packet.checksum ^= data[i];
    }
    packet.footer = PACKET_FOOTER;
    
    // 发送整个数据包
    return UART_SendData(uart, (uint8_t*)&packet, length + 4);
}

// 接收数据包
UART_Status_t receive_packet(UART_Handle_t *uart, uint8_t *data, uint8_t *length)
{
    uint8_t rxByte;
    static uint8_t state = 0;
    static DataPacket_t packet;
    static uint8_t dataIndex = 0;
    
    while (UART_ReceiveByte(uart, &rxByte) == UART_STATUS_SUCCESS) {
        switch (state) {
            case 0: // 等待包头
                if (rxByte == PACKET_HEADER) {
                    packet.header = rxByte;
                    state = 1;
                }
                break;
                
            case 1: // 接收长度
                packet.length = rxByte;
                dataIndex = 0;
                state = 2;
                break;
                
            case 2: // 接收数据
                packet.data[dataIndex++] = rxByte;
                if (dataIndex >= packet.length) {
                    state = 3;
                }
                break;
                
            case 3: // 接收校验和
                packet.checksum = rxByte;
                state = 4;
                break;
                
            case 4: // 接收包尾
                if (rxByte == PACKET_FOOTER) {
                    // 验证校验和
                    uint8_t calc_checksum = 0;
                    for (int i = 0; i < packet.length; i++) {
                        calc_checksum ^= packet.data[i];
                    }
                    
                    if (calc_checksum == packet.checksum) {
                        memcpy(data, packet.data, packet.length);
                        *length = packet.length;
                        state = 0;
                        return UART_STATUS_SUCCESS;
                    }
                }
                state = 0;
                break;
        }
    }
    
    return UART_STATUS_BUFFER_EMPTY;
}
```

### 命令行接口示例

```c
#define CMD_BUFFER_SIZE 128

void command_line_interface(void)
{
    static char cmdBuffer[CMD_BUFFER_SIZE];
    static uint8_t cmdIndex = 0;
    uint8_t rxChar;
    
    while (UART_ReceiveByte(&uart, &rxChar) == UART_STATUS_SUCCESS) {
        if (rxChar == '\r' || rxChar == '\n') {
            // 命令结束
            cmdBuffer[cmdIndex] = '\0';
            
            if (cmdIndex > 0) {
                process_command(cmdBuffer);
                cmdIndex = 0;
            }
            
            UART_SendString(&uart, "\n> ");
        } else if (rxChar == '\b' || rxChar == 0x7F) {
            // 退格键
            if (cmdIndex > 0) {
                cmdIndex--;
                UART_SendString(&uart, "\b \b");
            }
        } else if (cmdIndex < CMD_BUFFER_SIZE - 1) {
            // 普通字符
            cmdBuffer[cmdIndex++] = rxChar;
            UART_SendByte(&uart, rxChar);  // 回显
        }
    }
}

void process_command(const char *cmd)
{
    if (strcmp(cmd, "help") == 0) {
        UART_SendString(&uart, "可用命令:\n");
        UART_SendString(&uart, "  help  - 显示帮助\n");
        UART_SendString(&uart, "  status - 显示状态\n");
        UART_SendString(&uart, "  reset  - 重启系统\n");
    } else if (strcmp(cmd, "status") == 0) {
        UART_SendString(&uart, "系统运行正常\n");
    } else if (strcmp(cmd, "reset") == 0) {
        UART_SendString(&uart, "系统重启中...\n");
        NVIC_SystemReset();
    } else {
        UART_SendString(&uart, "未知命令，输入 help 查看帮助\n");
    }
}
```

## 性能参数

### 通信性能
- **最大波特率**: 1.5Mbps
- **推荐波特率**: 115200 bps
- **数据吞吐量**: ~14KB/s @ 115200 bps
- **中断响应时间**: <10μs
- **缓冲区延迟**: <1ms (256字节缓冲区)

### 资源占用
- **RAM占用**: 512字节 (发送+接收缓冲区)
- **Flash占用**: ~2KB (驱动程序)
- **CPU占用**: <5% @ 115200 bps

## 注意事项

### 硬件注意事项
1. **电平匹配**: 确保通信双方电平兼容(3.3V/5V)
2. **地线连接**: 通信设备必须共地
3. **线缆长度**: RS-232标准建议<15米
4. **波特率匹配**: 确保通信双方波特率一致

### 软件注意事项
1. **中断优先级**: 设置合适的中断优先级
2. **缓冲区溢出**: 及时处理接收数据，避免缓冲区溢出
3. **线程安全**: 多线程环境下注意同步
4. **错误处理**: 妥善处理通信错误

### 性能优化
1. **DMA使用**: 大数据量传输考虑使用DMA
2. **批量处理**: 批量发送数据提高效率
3. **缓冲区调整**: 根据应用调整缓冲区大小
4. **中断频率**: 调整FIFO阈值减少中断频率

## 常见问题

### Q1: 数据乱码或丢失
**原因**:
- 波特率不匹配
- 数据格式不一致
- 缓冲区溢出

**解决方案**:
- 检查波特率配置
- 确认数据位、校验位、停止位设置
- 增加缓冲区大小或及时处理数据

### Q2: 发送数据无响应
**原因**:
- 线路连接错误
- 发送缓冲区满
- 对方设备未准备好

**解决方案**:
- 检查TX/RX线连接
- 检查发送缓冲区状态
- 确认对方设备工作状态

### Q3: 中断服务异常
**原因**:
- 中断服务函数未正确配置
- 中断优先级设置不当
- 中断服务函数执行时间过长

**解决方案**:
- 确认中断向量表配置
- 调整中断优先级
- 简化中断服务函数逻辑

### Q4: 性能不达预期
**原因**:
- 缓冲区大小不合适
- 中断频率过高
- CPU处理能力不足

**解决方案**:
- 调整缓冲区大小
- 优化中断处理逻辑
- 考虑使用DMA

## 调试技巧

### 回环测试
```c
void loopback_test(void)
{
    uint8_t testData[] = {0x01, 0x02, 0x03, 0x04, 0x05};
    uint8_t rxBuffer[sizeof(testData)];
    uint16_t receivedLen;
    
    // 发送测试数据
    UART_SendData(&uart, testData, sizeof(testData));
    
    // 延时等待接收
    mspm0_delay_ms(10);
    
    // 接收数据
    UART_Status_t status = UART_ReceiveData(&uart, rxBuffer, 
                                           sizeof(rxBuffer), &receivedLen);
    
    if (status == UART_STATUS_SUCCESS && receivedLen == sizeof(testData)) {
        if (memcmp(testData, rxBuffer, sizeof(testData)) == 0) {
            printf("回环测试成功\n");
        } else {
            printf("数据不匹配\n");
        }
    } else {
        printf("接收失败，接收长度: %d\n", receivedLen);
    }
}
```

### 统计信息
```c
typedef struct {
    uint32_t txBytes;
    uint32_t rxBytes;
    uint32_t txErrors;
    uint32_t rxErrors;
    uint32_t bufferOverflows;
} UART_Statistics_t;

UART_Statistics_t uartStats = {0};

void print_uart_statistics(void)
{
    printf("UART统计信息:\n");
    printf("  发送字节数: %lu\n", uartStats.txBytes);
    printf("  接收字节数: %lu\n", uartStats.rxBytes);
    printf("  发送错误: %lu\n", uartStats.txErrors);
    printf("  接收错误: %lu\n", uartStats.rxErrors);
    printf("  缓冲区溢出: %lu\n", uartStats.bufferOverflows);
}
```

## 版本历史

| 版本 | 日期 | 修改内容 |
|------|------|----------|
| v1.0 | 2024-01 | 初始版本，基本UART功能 |

## 参考资料

1. [MSPM0G3507 UART用户指南](https://www.ti.com/product/MSPM0G3507)
2. [RS-232标准规范](https://en.wikipedia.org/wiki/RS-232)
3. [UART通信原理](https://en.wikipedia.org/wiki/Universal_asynchronous_receiver-transmitter) 