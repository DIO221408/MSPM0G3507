# Clock时钟配置模块技术手册

## 1. 模块概述

### 1.1 功能简介

Clock时钟配置模块是为MSPM0G3507微控制器设计的系统时钟管理驱动程序，提供精确的时间测量、延时控制和系统滴答计时功能。该模块基于ARM Cortex-M0+的SysTick定时器实现，为智能配送小车系统提供可靠的时基服务。

### 1.2 主要特性

- **精确延时**：提供毫秒级和微秒级精确延时功能
- **时间获取**：系统运行时间的毫秒级获取
- **SysTick集成**：基于ARM Cortex-M0+ SysTick定时器
- **中断驱动**：SysTick中断自动更新系统时钟
- **轻量级设计**：最小化资源占用，高效运行

### 1.3 技术规格

| 参数 | 值 | 说明 |
|------|----|----|
| 支持芯片 | MSPM0G3507 | TI微控制器 |
| 时钟精度 | 1ms | SysTick中断周期 |
| 最大计时 | 2^32 ms | 约49.7天 |
| 微秒延时精度 | ±1μs | 基于CPU时钟 |
| 中断优先级 | 0 | 最高优先级 |

## 2. 系统架构

### 2.1 模块结构

```
Clock模块
├── SysTick定时器
│   ├── 硬件定时器
│   ├── 中断处理
│   └── 时钟分频
├── 时间管理
│   ├── 毫秒计数器
│   ├── 延时函数
│   └── 时间获取
└── API接口
    ├── 初始化接口
    ├── 延时接口
    └── 时间查询接口
```

### 2.2 时钟源配置

```
CPU时钟 (CPUCLK_FREQ)
    ↓ 分频
SysTick定时器 (CPUCLK_FREQ/1000)
    ↓ 中断 (1ms)
毫秒计数器 (tick_ms)
    ↓ 应用
延时函数 / 时间获取
```

## 3. API接口详细说明

### 3.1 全局变量

#### 3.1.1 tick_ms

```c
extern volatile unsigned long tick_ms;
```

**功能描述**：系统毫秒计数器，自系统启动后累加

**数据类型**：`volatile unsigned long`

**更新方式**：SysTick中断自动递增

**使用注意**：
- 只读变量，不要直接修改
- 约49.7天后会溢出重置
- 可用于时间戳和超时判断

### 3.2 初始化函数

#### 3.2.1 SysTick_Init

```c
void SysTick_Init(void);
```

**功能描述**：初始化SysTick定时器

**配置参数**：
- 重载值：`CPUCLK_FREQ/1000` (1ms周期)
- 中断优先级：0 (最高优先级)
- 中断使能：开启
- 定时器使能：开启

**使用示例**：
```c
int main(void) {
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化系统时钟
    SysTick_Init();
    
    // 现在可以使用时钟相关功能
    mspm0_delay_ms(1000);  // 延时1秒
    
    while(1) {
        // 主循环
    }
}
```

### 3.3 延时函数

#### 3.3.1 mspm0_delay_ms

```c
int mspm0_delay_ms(unsigned long num_ms);
```

**功能描述**：毫秒级精确延时

**参数**：
- `num_ms`：延时时间（毫秒）

**返回值**：
- `0`：延时完成

**实现原理**：基于SysTick中断的毫秒计数器实现精确延时

**使用示例**：
```c
// 延时100毫秒
mspm0_delay_ms(100);

// 延时1秒
mspm0_delay_ms(1000);

// 在循环中使用
for (int i = 0; i < 10; i++) {
    printf("计数: %d\n", i);
    mspm0_delay_ms(500);  // 每次延时500ms
}
```

**注意事项**：
- 阻塞式延时，延时期间CPU无法执行其他任务
- 最小延时1ms，精度±1ms
- 适用于简单的时序控制

#### 3.3.2 mspm0_delay_us

```c
int mspm0_delay_us(unsigned long num_us);
```

**功能描述**：微秒级延时

**参数**：
- `num_us`：延时时间（微秒）

**返回值**：
- `0`：延时完成

**实现原理**：基于CPU时钟周期的忙等待循环

**使用示例**：
```c
// 延时10微秒
mspm0_delay_us(10);

// 延时100微秒
mspm0_delay_us(100);

// 精确时序控制
digitalWrite(pin, HIGH);
mspm0_delay_us(2);  // 精确的2微秒延时
digitalWrite(pin, LOW);
```

**注意事项**：
- 基于CPU主频计算，受系统时钟频率影响
- 精度取决于编译器优化和CPU负载
- 适用于需要微秒级精度的时序控制

### 3.4 时间获取函数

#### 3.4.1 mspm0_get_clock_ms

```c
int mspm0_get_clock_ms(unsigned long *count);
```

**功能描述**：获取系统运行时间（毫秒）

**参数**：
- `count`：输出参数，接收当前毫秒计数

**返回值**：
- `0`：获取成功
- `1`：参数错误（count为NULL）

**使用示例**：
```c
unsigned long current_time;
unsigned long start_time;

// 获取开始时间
if (mspm0_get_clock_ms(&start_time) == 0) {
    printf("开始时间: %lu ms\n", start_time);
}

// 执行某些操作
do_something();

// 获取当前时间并计算耗时
if (mspm0_get_clock_ms(&current_time) == 0) {
    unsigned long elapsed = current_time - start_time;
    printf("操作耗时: %lu ms\n", elapsed);
}
```

**应用场景**：
- 性能测试和时间统计
- 超时检测
- 时间戳记录
- 任务调度

### 3.5 中断处理函数

#### 3.5.1 SysTick_Handler

```c
void SysTick_Handler(void);
```

**功能描述**：SysTick中断服务程序

**执行周期**：每1ms执行一次

**主要任务**：递增毫秒计数器 `tick_ms`

**注意事项**：
- 中断服务程序，自动调用
- 不要在应用代码中直接调用
- 保持简短高效的执行

## 4. 使用指南

### 4.1 基本初始化流程

```c
#include "clock.h"

int main(void) {
    // 1. 系统基础初始化
    SYSCFG_DL_init();
    
    // 2. 初始化时钟模块
    SysTick_Init();
    
    // 3. 时钟模块现在可以使用
    printf("系统时钟初始化完成\n");
    
    // 测试延时功能
    printf("开始延时测试...\n");
    mspm0_delay_ms(1000);
    printf("延时1秒完成\n");
    
    while (1) {
        // 主循环
        main_loop();
        mspm0_delay_ms(10);  // 10ms周期
    }
}
```

### 4.2 性能测试示例

```c
void performance_test(void) {
    unsigned long start_time, end_time;
    
    // 获取开始时间
    mspm0_get_clock_ms(&start_time);
    
    // 执行需要测试的函数
    complex_calculation();
    
    // 获取结束时间
    mspm0_get_clock_ms(&end_time);
    
    // 计算并显示耗时
    unsigned long elapsed = end_time - start_time;
    printf("函数执行耗时: %lu ms\n", elapsed);
}
```

### 4.3 超时检测示例

```c
bool wait_for_condition_with_timeout(uint32_t timeout_ms) {
    unsigned long start_time;
    unsigned long current_time;
    
    // 记录开始时间
    mspm0_get_clock_ms(&start_time);
    
    while (1) {
        // 检查条件是否满足
        if (check_condition()) {
            return true;  // 条件满足
        }
        
        // 检查是否超时
        mspm0_get_clock_ms(&current_time);
        if ((current_time - start_time) >= timeout_ms) {
            return false;  // 超时
        }
        
        // 短暂延时避免CPU占用过高
        mspm0_delay_ms(1);
    }
}

// 使用示例
if (wait_for_condition_with_timeout(5000)) {
    printf("条件在5秒内满足\n");
} else {
    printf("等待超时\n");
}
```

### 4.4 定时任务示例

```c
void timed_tasks(void) {
    static unsigned long last_1s_task = 0;
    static unsigned long last_100ms_task = 0;
    unsigned long current_time;
    
    mspm0_get_clock_ms(&current_time);
    
    // 100ms任务
    if ((current_time - last_100ms_task) >= 100) {
        last_100ms_task = current_time;
        fast_periodic_task();
    }
    
    // 1秒任务
    if ((current_time - last_1s_task) >= 1000) {
        last_1s_task = current_time;
        slow_periodic_task();
    }
}
```

### 4.5 精确时序控制示例

```c
void generate_pwm_signal(void) {
    // 生成50%占空比，频率1KHz的PWM信号
    
    while (1) {
        // 高电平500微秒
        GPIO_SetHigh(PWM_PIN);
        mspm0_delay_us(500);
        
        // 低电平500微秒
        GPIO_SetLow(PWM_PIN);
        mspm0_delay_us(500);
    }
}

void spi_bit_bang(uint8_t data) {
    for (int i = 7; i >= 0; i--) {
        // 设置数据线
        if (data & (1 << i)) {
            GPIO_SetHigh(MOSI_PIN);
        } else {
            GPIO_SetLow(MOSI_PIN);
        }
        
        // 时钟低电平保持时间
        mspm0_delay_us(1);
        
        // 时钟上升沿
        GPIO_SetHigh(SCK_PIN);
        mspm0_delay_us(1);
        
        // 时钟下降沿
        GPIO_SetLow(SCK_PIN);
    }
}
```

## 5. 高级应用

### 5.1 时间戳系统

```c
typedef struct {
    unsigned long timestamp;
    char event[32];
} TimeStampEvent_t;

TimeStampEvent_t events[100];
int event_count = 0;

void add_timestamp_event(const char* event_name) {
    if (event_count < 100) {
        mspm0_get_clock_ms(&events[event_count].timestamp);
        strncpy(events[event_count].event, event_name, 31);
        events[event_count].event[31] = '\0';
        event_count++;
    }
}

void print_event_timeline(void) {
    printf("事件时间线:\n");
    for (int i = 0; i < event_count; i++) {
        printf("[%lu ms] %s\n", events[i].timestamp, events[i].event);
    }
}
```

### 5.2 性能监控

```c
typedef struct {
    unsigned long total_time;
    unsigned long call_count;
    unsigned long max_time;
    unsigned long min_time;
} PerformanceStats_t;

PerformanceStats_t function_stats;

void monitor_function_performance(void (*func)(void)) {
    unsigned long start, end, elapsed;
    
    mspm0_get_clock_ms(&start);
    func();  // 执行被监控的函数
    mspm0_get_clock_ms(&end);
    
    elapsed = end - start;
    
    function_stats.total_time += elapsed;
    function_stats.call_count++;
    
    if (elapsed > function_stats.max_time) {
        function_stats.max_time = elapsed;
    }
    
    if (function_stats.call_count == 1 || elapsed < function_stats.min_time) {
        function_stats.min_time = elapsed;
    }
}

void print_performance_stats(void) {
    if (function_stats.call_count > 0) {
        unsigned long avg_time = function_stats.total_time / function_stats.call_count;
        printf("性能统计:\n");
        printf("调用次数: %lu\n", function_stats.call_count);
        printf("平均耗时: %lu ms\n", avg_time);
        printf("最大耗时: %lu ms\n", function_stats.max_time);
        printf("最小耗时: %lu ms\n", function_stats.min_time);
        printf("总耗时: %lu ms\n", function_stats.total_time);
    }
}
```

## 6. 故障排除

### 6.1 常见问题

**问题1：延时不准确**
- 检查CPU时钟频率配置是否正确
- 确认CPUCLK_FREQ宏定义与实际时钟一致
- 检查编译器优化级别对微秒延时的影响

**问题2：时间计数停止**
- 检查SysTick中断是否被禁用
- 确认中断优先级配置是否正确
- 检查是否有长时间的中断禁用代码

**问题3：时间溢出**
- tick_ms变量会在约49.7天后溢出
- 需要在应用层处理溢出情况
- 使用相对时间差值而非绝对时间

### 6.2 调试方法

1. **时钟状态检查**：
```c
void check_clock_status(void) {
    unsigned long current_time;
    static unsigned long last_time = 0;
    
    mspm0_get_clock_ms(&current_time);
    printf("当前时间: %lu ms, 增量: %lu ms\n", 
           current_time, current_time - last_time);
    last_time = current_time;
}
```

2. **中断计数验证**：
```c
volatile unsigned long interrupt_count = 0;

// 在SysTick_Handler中添加
void SysTick_Handler(void) {
    tick_ms++;
    interrupt_count++;  // 调试计数
}

// 验证中断频率
void verify_interrupt_frequency(void) {
    unsigned long start_count = interrupt_count;
    mspm0_delay_ms(1000);
    unsigned long end_count = interrupt_count;
    printf("1秒内中断次数: %lu (期望: 1000)\n", end_count - start_count);
}
```

## 7. 性能优化

### 7.1 延时优化

- 对于短延时（<10ms），考虑使用微秒延时
- 长延时时可以让CPU进入低功耗模式
- 避免在中断服务程序中使用延时函数

### 7.2 时间获取优化

```c
// 避免频繁调用mspm0_get_clock_ms
static inline unsigned long get_tick_ms(void) {
    return tick_ms;  // 直接读取全局变量
}
```

### 7.3 内存优化

- 使用合适的数据类型（避免不必要的long long）
- 静态分配时间戳缓冲区
- 及时清理不需要的时间记录

## 8. 注意事项

### 8.1 使用限制

- SysTick计数器约49.7天后溢出
- 微秒延时精度受CPU频率和编译器优化影响
- 在中断服务程序中应避免使用延时函数

### 8.2 移植注意事项

- 确认目标芯片的CPUCLK_FREQ值
- 检查SysTick寄存器地址是否正确
- 验证中断向量表配置

### 8.3 并发安全

- tick_ms变量是volatile类型，读取操作是原子的
- 在关键时序代码中可考虑临时禁用中断
- 避免在多任务环境中的竞态条件

---

**版本信息**：
- 文档版本：v1.0
- 适用固件版本：MSPM0G3507
- 最后更新：2024年
- 维护者：智能配送小车项目组 