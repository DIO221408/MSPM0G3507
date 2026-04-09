# UART_XDS_PC调试通信模块使用指南

## 模块概述

UART_XDS_PC模块是专为通过XDS调试器与PC进行调试通信而设计的高级UART驱动。该模块在标准UART功能基础上增加了行模式处理、printf格式化输出、命令行交互等调试友好的功能，是嵌入式系统开发和调试的理想选择。

## 硬件规格

### 通信特性
- **基于**: 标准UART通信
- **目标**: PC调试终端(通过XDS连接)
- **推荐波特率**: 115200 bps
- **数据格式**: 8数据位，无校验，1停止位
- **流控制**: 无硬件流控制
- **虚拟连接**: 通过XDS调试器虚拟COM端口

### 缓冲区配置
- **发送缓冲区**: 512字节循环缓冲区
- **接收缓冲区**: 512字节循环缓冲区
- **行缓冲区**: 128字节行处理缓冲区
- **FIFO支持**: 硬件16字节FIFO
- **中断驱动**: 完全中断驱动架构

## 连接方式

### XDS调试器连接
```
PC ←→ USB ←→ XDS Debugger ←→ JTAG/SWD ←→ MSPM0G3507
                                           ↓
                                      Virtual UART
                                      (UART_XDS_PC)
```

### 引脚配置
| 功能 | MSPM0G3507引脚 | XDS连接 | 说明 |
|------|---------------|---------|------|
| TX | UART_XDS_PC_TX | Virtual | 虚拟发送到PC |
| RX | UART_XDS_PC_RX | Virtual | 虚拟接收来自PC |

### SysConfig配置

```c
// UART_XDS_PC配置
UART Instance: UART_XDS_PC (通常是UART0)
- TX Pin: 系统预定义
- RX Pin: 系统预定义
- Baud Rate: 115200
- Data Bits: 8
- Parity: None
- Stop Bits: 1
- Enable TX Interrupt: Yes
- Enable RX Interrupt: Yes
```

## 数据结构

### 状态枚举

```c
typedef enum {
    UART_XDS_PC_STATUS_SUCCESS = 0,    // 操作成功
    UART_XDS_PC_STATUS_ERROR,          // 一般错误
    UART_XDS_PC_STATUS_BUSY,           // 设备忙
    UART_XDS_PC_STATUS_TIMEOUT,        // 超时
    UART_XDS_PC_STATUS_BUFFER_FULL,    // 缓冲区满
    UART_XDS_PC_STATUS_BUFFER_EMPTY,   // 缓冲区空
    UART_XDS_PC_STATUS_LINE_READY      // 行数据就绪
} UART_XDS_PC_Status_t;
```

### 配置结构体

```c
typedef struct {
    uint32_t baudRate;          // 波特率(默认115200)
    bool enableTxInterrupt;     // 发送中断使能
    bool enableRxInterrupt;     // 接收中断使能
    bool enableLineMode;        // 行模式使能
    char lineTerminator;        // 行结束符(默认'\n')
} UART_XDS_PC_Config_t;
```

### 行缓冲区结构体

```c
typedef struct {
    char buffer[UART_XDS_PC_LINE_BUFFER_SIZE];  // 行缓冲区
    volatile uint16_t length;                   // 当前长度
    volatile bool ready;                        // 行就绪标志
    char terminator;                           // 结束符
} UART_XDS_PC_LineBuffer_t;
```

## API接口

### 初始化函数

```c
UART_XDS_PC_Status_t UART_XDS_PC_Init(UART_XDS_PC_Handle_t *handle, 
                                       const UART_XDS_PC_Config_t *config);
```

**功能**: 初始化UART_XDS_PC驱动
**特性**:
- 配置缓冲区和中断
- 设置行模式和结束符
- 启用调试通信

**使用示例**:
```c
UART_XDS_PC_Handle_t xdsUart;
UART_XDS_PC_Config_t config = {
    .baudRate = 115200,
    .enableTxInterrupt = true,
    .enableRxInterrupt = true,
    .enableLineMode = true,
    .lineTerminator = '\n'
};

UART_XDS_PC_Status_t status = UART_XDS_PC_Init(&xdsUart, &config);
```

### 格式化输出函数

#### Printf风格输出
```c
UART_XDS_PC_Status_t UART_XDS_PC_Printf(UART_XDS_PC_Handle_t *handle, 
                                         const char *format, ...);
```

#### 发送行(自动添加换行)
```c
UART_XDS_PC_Status_t UART_XDS_PC_SendLine(UART_XDS_PC_Handle_t *handle, 
                                           const char *str);
```

**使用示例**:
```c
// 格式化输出
int temp = 25;
float voltage = 3.3f;
UART_XDS_PC_Printf(&xdsUart, "温度: %d°C, 电压: %.2fV\n", temp, voltage);

// 发送行
UART_XDS_PC_SendLine(&xdsUart, "系统启动完成");

// 输出调试信息
UART_XDS_PC_Printf(&xdsUart, "[DEBUG] 函数 %s 第 %d 行\n", __func__, __LINE__);
```

### 行模式接收函数

#### 接收完整行
```c
UART_XDS_PC_Status_t UART_XDS_PC_ReceiveLine(UART_XDS_PC_Handle_t *handle, 
                                              char *line, uint16_t maxLength, 
                                              uint32_t timeout);
```

#### 检查行就绪状态
```c
bool UART_XDS_PC_IsLineReady(UART_XDS_PC_Handle_t *handle);
```

**使用示例**:
```c
char commandLine[64];

// 非阻塞检查
if (UART_XDS_PC_IsLineReady(&xdsUart)) {
    UART_XDS_PC_Status_t status = UART_XDS_PC_ReceiveLine(&xdsUart, 
                                                           commandLine, 
                                                           sizeof(commandLine), 
                                                           0);
    if (status == UART_XDS_PC_STATUS_SUCCESS) {
        printf("收到命令: %s\n", commandLine);
        process_debug_command(commandLine);
    }
}

// 阻塞等待
UART_XDS_PC_Status_t status = UART_XDS_PC_ReceiveLine(&xdsUart, 
                                                       commandLine, 
                                                       sizeof(commandLine), 
                                                       5000); // 5秒超时
```

### 数据传输函数

标准的字节和数据传输功能同样支持:

```c
UART_XDS_PC_Status_t UART_XDS_PC_SendByte(UART_XDS_PC_Handle_t *handle, uint8_t data);
UART_XDS_PC_Status_t UART_XDS_PC_SendData(UART_XDS_PC_Handle_t *handle, 
                                           const uint8_t *data, uint16_t length);
UART_XDS_PC_Status_t UART_XDS_PC_SendString(UART_XDS_PC_Handle_t *handle, 
                                             const char *str);
```

### 便利函数(默认实例)

```c
UART_XDS_PC_Status_t UART_XDS_PC_InitDefault(void);
UART_XDS_PC_Status_t UART_XDS_PC_DefaultSendString(const char *str);
UART_XDS_PC_Status_t UART_XDS_PC_DefaultSendLine(const char *str);
UART_XDS_PC_Status_t UART_XDS_PC_DefaultPrintf(const char *format, ...);
```

## 使用示例

### 基本调试输出

```c
#include "UART_XDS_PC.h"
#include "ti_msp_dl_config.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化调试UART
    UART_XDS_PC_InitDefault();
    
    // 发送启动信息
    UART_XDS_PC_DefaultPrintf("=== 系统启动 ===\n");
    UART_XDS_PC_DefaultPrintf("编译时间: %s %s\n", __DATE__, __TIME__);
    UART_XDS_PC_DefaultPrintf("处理器: MSPM0G3507\n");
    
    uint32_t systemClock = DL_SYSCTL_getSystemClockFreq();
    UART_XDS_PC_DefaultPrintf("系统时钟: %lu Hz\n", systemClock);
    
    while(1)
    {
        // 主循环
        UART_XDS_PC_DefaultPrintf("系统运行中...\n");
        mspm0_delay_ms(5000);
    }
}
```

### 交互式调试控制台

```c
#include "UART_XDS_PC.h"
#include <string.h>

void debug_console_task(void)
{
    static bool initialized = false;
    static UART_XDS_PC_Handle_t console;
    char cmdLine[128];
    
    if (!initialized) {
        UART_XDS_PC_Config_t config = {
            .baudRate = 115200,
            .enableTxInterrupt = true,
            .enableRxInterrupt = true,
            .enableLineMode = true,
            .lineTerminator = '\n'
        };
        
        UART_XDS_PC_Init(&console, &config);
        UART_XDS_PC_SendLine(&console, "调试控制台启动");
        UART_XDS_PC_SendLine(&console, "输入 'help' 查看可用命令");
        UART_XDS_PC_SendString(&console, "> ");
        initialized = true;
    }
    
    // 检查是否有命令输入
    if (UART_XDS_PC_IsLineReady(&console)) {
        UART_XDS_PC_Status_t status = UART_XDS_PC_ReceiveLine(&console, 
                                                               cmdLine, 
                                                               sizeof(cmdLine), 
                                                               0);
        
        if (status == UART_XDS_PC_STATUS_SUCCESS) {
            process_debug_command(&console, cmdLine);
            UART_XDS_PC_SendString(&console, "> ");
        }
    }
}

void process_debug_command(UART_XDS_PC_Handle_t *console, const char *cmd)
{
    if (strcmp(cmd, "help") == 0) {
        UART_XDS_PC_SendLine(console, "可用命令:");
        UART_XDS_PC_SendLine(console, "  help      - 显示此帮助");
        UART_XDS_PC_SendLine(console, "  status    - 显示系统状态");
        UART_XDS_PC_SendLine(console, "  reset     - 重启系统");
        UART_XDS_PC_SendLine(console, "  gpio <pin> - 读取GPIO状态");
        UART_XDS_PC_SendLine(console, "  mem <addr> - 读取内存");
        
    } else if (strcmp(cmd, "status") == 0) {
        UART_XDS_PC_Printf(console, "系统状态:\n");
        UART_XDS_PC_Printf(console, "  运行时间: %lu ms\n", tick_ms);
        UART_XDS_PC_Printf(console, "  系统时钟: %lu Hz\n", DL_SYSCTL_getSystemClockFreq());
        UART_XDS_PC_Printf(console, "  堆栈使用: %d bytes\n", get_stack_usage());
        
    } else if (strcmp(cmd, "reset") == 0) {
        UART_XDS_PC_SendLine(console, "系统重启中...");
        mspm0_delay_ms(100);
        NVIC_SystemReset();
        
    } else if (strncmp(cmd, "gpio ", 5) == 0) {
        // GPIO命令处理
        handle_gpio_command(console, cmd + 5);
        
    } else if (strncmp(cmd, "mem ", 4) == 0) {
        // 内存命令处理
        handle_memory_command(console, cmd + 4);
        
    } else {
        UART_XDS_PC_Printf(console, "未知命令: %s\n", cmd);
        UART_XDS_PC_SendLine(console, "输入 'help' 查看可用命令");
    }
}
```

### 实时数据监控

```c
void data_monitor_task(void)
{
    static uint32_t lastPrintTime = 0;
    uint32_t currentTime;
    
    mspm0_get_clock_ms(&currentTime);
    
    // 每秒输出一次监控数据
    if (currentTime - lastPrintTime >= 1000) {
        // 读取传感器数据
        float temperature = read_temperature();
        uint16_t distance = Read_Ultrasonic();
        uint16_t battery_mv = read_battery_voltage();
        
        // 输出JSON格式数据便于解析
        UART_XDS_PC_DefaultPrintf("{"
                                  "\"time\":%lu,"
                                  "\"temp\":%.2f,"
                                  "\"dist\":%d,"
                                  "\"bat\":%d"
                                  "}\n",
                                  currentTime,
                                  temperature,
                                  distance,
                                  battery_mv);
        
        lastPrintTime = currentTime;
    }
}
```

### 错误日志系统

```c
typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} LogLevel_t;

const char* logLevelNames[] = {
    "DEBUG", "INFO", "WARN", "ERROR", "FATAL"
};

void log_message(LogLevel_t level, const char *module, const char *format, ...)
{
    uint32_t timestamp;
    mspm0_get_clock_ms(&timestamp);
    
    // 输出时间戳和日志级别
    UART_XDS_PC_DefaultPrintf("[%8lu] [%s] [%s] ", 
                              timestamp, 
                              logLevelNames[level], 
                              module);
    
    // 输出格式化消息
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    UART_XDS_PC_DefaultSendLine(buffer);
}

// 使用宏简化调用
#define LOG_DEBUG(module, ...) log_message(LOG_LEVEL_DEBUG, module, __VA_ARGS__)
#define LOG_INFO(module, ...)  log_message(LOG_LEVEL_INFO, module, __VA_ARGS__)
#define LOG_WARN(module, ...)  log_message(LOG_LEVEL_WARN, module, __VA_ARGS__)
#define LOG_ERROR(module, ...) log_message(LOG_LEVEL_ERROR, module, __VA_ARGS__)
#define LOG_FATAL(module, ...) log_message(LOG_LEVEL_FATAL, module, __VA_ARGS__)

// 使用示例
void some_function(void)
{
    LOG_INFO("MAIN", "系统初始化开始");
    
    if (init_sensors() != 0) {
        LOG_ERROR("SENSOR", "传感器初始化失败");
        return;
    }
    
    LOG_DEBUG("SENSOR", "温度传感器初始化成功");
    LOG_INFO("MAIN", "系统初始化完成");
}
```

### 断言和调试宏

```c
// 调试断言
#ifdef DEBUG
#define ASSERT(condition) \
    do { \
        if (!(condition)) { \
            UART_XDS_PC_DefaultPrintf("ASSERT失败: %s:%d %s\n", \
                                      __FILE__, __LINE__, #condition); \
            while(1); \
        } \
    } while(0)
#else
#define ASSERT(condition) ((void)0)
#endif

// 调试打印
#ifdef DEBUG
#define DEBUG_PRINT(...) UART_XDS_PC_DefaultPrintf(__VA_ARGS__)
#else
#define DEBUG_PRINT(...) ((void)0)
#endif

// 函数进入/退出跟踪
#ifdef DEBUG
#define TRACE_ENTER() DEBUG_PRINT("[TRACE] 进入 %s\n", __func__)
#define TRACE_EXIT()  DEBUG_PRINT("[TRACE] 退出 %s\n", __func__)
#else
#define TRACE_ENTER() ((void)0)
#define TRACE_EXIT()  ((void)0)
#endif

// 使用示例
int important_function(int param)
{
    TRACE_ENTER();
    ASSERT(param > 0);
    
    DEBUG_PRINT("处理参数: %d\n", param);
    
    int result = param * 2;
    
    TRACE_EXIT();
    return result;
}
```

## 性能参数

### 通信性能
- **波特率**: 115200 bps (推荐)
- **数据吞吐量**: ~14KB/s
- **缓冲区大小**: 512字节(发送) + 512字节(接收)
- **行缓冲区**: 128字节
- **中断响应**: <10μs

### 调试功能
- **Printf支持**: 完整格式化输出
- **行模式**: 自动行分割和处理
- **超时控制**: 可配置超时机制
- **虚拟连接**: 无需物理串口线

## 注意事项

### 调试器连接
1. **XDS连接**: 确保XDS调试器正确连接
2. **驱动安装**: 安装正确的XDS驱动程序
3. **端口识别**: 在设备管理器中确认虚拟COM端口
4. **权限问题**: 确保有访问串口的权限

### 软件配置
1. **终端设置**: PC端终端软件波特率设置为115200
2. **行结束符**: 建议使用LF(\n)作为行结束符
3. **缓冲区管理**: 避免长时间不处理接收数据
4. **中断优先级**: 设置合适的中断优先级

### 调试最佳实践
1. **分层日志**: 使用不同日志级别
2. **时间戳**: 添加时间戳便于分析
3. **模块标识**: 在日志中标识模块来源
4. **格式化输出**: 使用结构化数据格式(JSON等)

## 常见问题

### Q1: 无法建立通信连接
**原因**:
- XDS调试器连接问题
- 虚拟COM端口未识别
- 波特率设置错误

**解决方案**:
- 检查XDS硬件连接
- 重新安装XDS驱动
- 确认终端软件波特率设置

### Q2: 数据输出不完整
**原因**:
- 缓冲区溢出
- 中断处理异常
- 终端软件问题

**解决方案**:
- 增加发送缓冲区大小
- 检查中断服务函数
- 更换终端软件测试

### Q3: Printf输出格式错误
**原因**:
- 格式字符串错误
- 参数类型不匹配
- 缓冲区大小限制

**解决方案**:
- 检查格式字符串语法
- 确认参数类型匹配
- 增加Printf缓冲区大小

### Q4: 行模式无法正常工作
**原因**:
- 行结束符设置错误
- 缓冲区大小不足
- 终端软件发送设置

**解决方案**:
- 统一行结束符设置
- 增加行缓冲区大小
- 检查终端软件行结束符设置

## 调试技巧

### 连接测试
```c
void test_debug_connection(void)
{
    UART_XDS_PC_DefaultSendLine("=== 连接测试 ===");
    
    for (int i = 0; i < 10; i++) {
        UART_XDS_PC_DefaultPrintf("测试消息 %d\n", i);
        mspm0_delay_ms(100);
    }
    
    UART_XDS_PC_DefaultSendLine("连接测试完成");
}
```

### 性能测试
```c
void test_debug_performance(void)
{
    uint32_t startTime, endTime;
    const int messageCount = 100;
    
    mspm0_get_clock_ms(&startTime);
    
    for (int i = 0; i < messageCount; i++) {
        UART_XDS_PC_DefaultPrintf("性能测试消息 %03d\n", i);
    }
    
    mspm0_get_clock_ms(&endTime);
    
    uint32_t totalTime = endTime - startTime;
    float messagesPerSecond = (float)messageCount * 1000.0f / totalTime;
    
    UART_XDS_PC_DefaultPrintf("性能测试结果:\n");
    UART_XDS_PC_DefaultPrintf("  消息数量: %d\n", messageCount);
    UART_XDS_PC_DefaultPrintf("  总耗时: %lu ms\n", totalTime);
    UART_XDS_PC_DefaultPrintf("  消息速率: %.2f msg/s\n", messagesPerSecond);
}
```

## 版本历史

| 版本 | 日期 | 修改内容 |
|------|------|----------|
| v1.0 | 2024-01 | 初始版本，基本调试通信功能 |

## 参考资料

1. [TI XDS调试器用户指南](https://www.ti.com/tool/XDS)
2. [MSPM0G3507 UART调试指南](https://www.ti.com/product/MSPM0G3507)
3. [Code Composer Studio调试指南](https://www.ti.com/tool/CCSTUDIO) 