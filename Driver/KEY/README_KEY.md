# 轻触按键驱动 (KEY Driver)

## 概述

本驱动程序为 MSPM0G3507 微控制器上的轻触按键 S3 提供了完整的驱动支持。按键连接在 GPIO B.21 引脚，支持中断触发和轮询两种工作模式。

## 硬件配置

- **按键位置**: S3
- **GPIO端口**: GPIOB
- **GPIO引脚**: PIN_21 (Package Pin 20)
- **电路配置**: 内部上拉电阻，按下时为低电平
- **中断配置**: 下降沿触发

## 功能特性

### 核心功能
- ✅ 按键防抖处理 (20ms)
- ✅ 按键状态检测 (按下/释放)
- ✅ 按键事件检测 (按下事件/释放事件/长按事件)
- ✅ 长按检测 (1秒)
- ✅ 中断支持
- ✅ 阻塞式和非阻塞式API

### 状态机设计
驱动采用状态机设计，包含三个状态：
1. **RELEASED**: 按键释放状态
2. **DEBOUNCING**: 防抖状态
3. **PRESSED**: 按键按下状态

## API接口

### 初始化函数
```c
void KEY_Init(void);
```
- 功能：初始化按键驱动
- 参数：无
- 返回：无
- 说明：需要在使用按键前调用

### 按键扫描函数
```c
void KEY_Scan(void);
```
- 功能：扫描按键状态，需要定时调用
- 参数：无
- 返回：无
- 建议：每10ms调用一次

### 事件获取函数
```c
KEY_Event_t KEY_GetEvent(void);
```
- 功能：获取当前按键事件
- 参数：无
- 返回：KEY_Event_t 事件类型
- 事件类型：
  - `KEY_EVENT_NONE`: 无事件
  - `KEY_EVENT_PRESS`: 按下事件
  - `KEY_EVENT_RELEASE`: 释放事件
  - `KEY_EVENT_LONG_PRESS`: 长按事件

### 状态查询函数
```c
bool KEY_IsPressed(void);
```
- 功能：查询按键是否处于按下状态
- 参数：无
- 返回：true-按键按下，false-按键释放

### 事件清除函数
```c
void KEY_ClearEvent(void);
```
- 功能：清除当前按键事件
- 参数：无
- 返回：无

### 中断处理函数
```c
void KEY_IRQHandler(void);
```
- 功能：按键中断处理
- 参数：无
- 返回：无
- 说明：需要在GPIOB_IRQHandler中调用

### 阻塞式检测函数
```c
bool KEY_WaitForPress(uint32_t timeout_ms);
void KEY_WaitForRelease(void);
```
- 功能：阻塞式等待按键按下/释放
- 参数：timeout_ms - 超时时间(毫秒)
- 返回：bool - 是否检测到按键
- 注意：会阻塞程序执行

## 使用方法

### 方法1：事件驱动方式 (推荐)

```c
#include "KEY.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    KEY_Init();
    
    // 配置10ms定时器中断用于按键扫描
    // Timer_10ms_Config();
    
    while(1) {
        // 在定时器中断中调用 KEY_Scan()
        
        // 检查按键事件
        KEY_Event_t event = KEY_GetEvent();
        switch(event) {
            case KEY_EVENT_PRESS:
                // 处理按键按下事件
                printf("按键按下\n");
                KEY_ClearEvent();
                break;
                
            case KEY_EVENT_RELEASE:
                // 处理按键释放事件
                printf("按键释放\n");
                KEY_ClearEvent();
                break;
                
            case KEY_EVENT_LONG_PRESS:
                // 处理长按事件
                printf("长按检测\n");
                KEY_ClearEvent();
                break;
                
            default:
                break;
        }
    }
}

// 10ms定时器中断处理函数
void Timer_10ms_IRQHandler(void)
{
    KEY_Scan();  // 定时扫描按键
}

// GPIO B 中断处理函数
void GPIOB_IRQHandler(void)
{
    KEY_IRQHandler();  // 处理按键中断
}
```

### 方法2：状态查询方式

```c
#include "KEY.h"

int main(void)
{
    SYSCFG_DL_init();
    KEY_Init();
    
    bool last_state = false;
    
    while(1) {
        KEY_Scan();  // 扫描按键
        
        bool current_state = KEY_IsPressed();
        if(current_state != last_state) {
            if(current_state) {
                printf("按键按下\n");
            } else {
                printf("按键释放\n");
            }
            last_state = current_state;
        }
        
        delay_ms(10);  // 延时10ms
    }
}
```

### 方法3：阻塞式检测

```c
#include "KEY.h"

int main(void)
{
    SYSCFG_DL_init();
    KEY_Init();
    
    while(1) {
        printf("等待按键按下...\n");
        
        // 等待按键按下，超时5秒
        if(KEY_WaitForPress(5000)) {
            printf("检测到按键按下\n");
            
            // 等待按键释放
            KEY_WaitForRelease();
            printf("按键已释放\n");
        } else {
            printf("超时\n");
        }
    }
}
```

## 配置参数

可以通过修改 `KEY.h` 中的宏定义来调整驱动参数：

```c
#define KEY_DEBOUNCE_TIME_MS        20      // 防抖时间 (毫秒)
#define KEY_LONG_PRESS_TIME_MS      1000    // 长按时间 (毫秒)
#define KEY_SCAN_INTERVAL_MS        10      // 按键扫描间隔 (毫秒)
```

## 注意事项

1. **定时器配置**: 需要配置一个10ms的定时器中断用于按键扫描
2. **中断使能**: 确保已使能GPIOB中断 (`NVIC_EnableIRQ(GPIOB_INT_IRQn)`)
3. **系统初始化**: 确保在使用前调用 `SYSCFG_DL_init()` 和 `KEY_Init()`
4. **防抖处理**: 驱动已内置防抖处理，无需额外处理
5. **事件清除**: 处理完事件后记得调用 `KEY_ClearEvent()` 清除事件

## 故障排除

### 按键无响应
1. 检查GPIO配置是否正确
2. 确认 `KEY_Init()` 已调用
3. 检查中断是否正确使能
4. 确认 `KEY_Scan()` 是否定时调用

### 按键误触发
1. 调整防抖时间 `KEY_DEBOUNCE_TIME_MS`
2. 检查硬件电路是否有干扰
3. 确认按键硬件质量

### 长按不工作
1. 检查长按时间设置 `KEY_LONG_PRESS_TIME_MS`
2. 确认扫描间隔设置正确
3. 检查事件处理是否及时清除

## 文件结构

```
Driver/KEY/
├── KEY.h              # 头文件
├── KEY.c              # 实现文件
├── KEY_Example.c      # 使用示例
└── README_KEY.md      # 说明文档
```

## 版本信息

- 版本：v1.0
- 日期：2024
- 作者：AI Assistant
- 兼容：MSPM0G3507 