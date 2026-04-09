# 超声波测距模块 (HC-SR04) 使用指南

## 模块概述

超声波测距模块基于HC-SR04传感器，使用超声波回声测距原理进行非接触式距离测量。该模块适用于2cm至400cm的距离检测，具有高精度和良好的稳定性。

## 硬件规格

### 传感器参数
- **传感器型号**: HC-SR04
- **工作电压**: 5V DC
- **工作电流**: 15mA
- **工作频率**: 40kHz
- **测量范围**: 2cm - 400cm（没测出来过400cm，可能室内空间不够吧）
- **测量精度**: 3mm
- **测量角度**: ≤15°
- **触发信号**: TTL脉冲

### 物理规格
- **尺寸**: 45mm × 20mm × 15mm
- **工作温度**: -15°C ~ +70°C
- **工作湿度**: <95%RH

## 引脚连接

### 连接表
| HC-SR04引脚 | MSPM0G3507引脚 | 功能 | 配置 |
|------------|---------------|------|------|
| VCC | 5V | 电源正极 | 外部5V供电 |
| GND | GND | 电源负极 | 接地 |
| Trig | GPIO_ULTRASONIC_PIN_TRIG | 触发信号 | 输出，推挽 |
| Echo | GPIO_ULTRASONIC_PIN_ECHO | 回声信号 | 输入，上拉 |

### SysConfig配置要求

```c
// GPIO配置
GPIO Group: GPIO_ULTRASONIC
- PIN_TRIG: 输出引脚，推挽模式
- PIN_ECHO: 输入引脚，上拉使能

// Timer配置  
Timer Group: TIMER_ULTRASONIC
- Timer Clock Prescaler: 80 (MCLK/80 = 400kHz)
- Timer Mode: One-shot Up Counting
- Desired Timer Period: 40ms (最大测量时间)
```

## 工作原理

### 测距原理
1. **触发阶段**: 向Trig引脚发送10μs高电平脉冲
2. **发射阶段**: 传感器发射8个40kHz超声波脉冲
3. **接收阶段**: Echo引脚变高，等待接收回声
4. **计算阶段**: Echo引脚变低，根据时间差计算距离

### 距离计算公式
```
距离(cm) = (回声时间(μs) × 声速(cm/μs)) / 2
声速 ≈ 0.034 cm/μs (20°C)
距离(cm) = 回声时间(μs) × 0.017
```

### 定时器配置
- **定时器频率**: 400kHz (2.5μs/计数)
- **最大计数**: 16000 (40ms)
- **分辨率**: 约0.043cm

## API接口

### 初始化函数

```c
void Ultrasonic_Init(void);
```

**功能**: 初始化超声波测距模块
- 设置GPIO初始状态
- 确保Trig引脚为低电平
- 等待系统稳定

**使用示例**:
```c
// 在main函数中调用
Ultrasonic_Init();
```

### 距离测量函数

```c
uint16_t Read_Ultrasonic(void);
```

**功能**: 执行一次距离测量
**返回值**: 
- 成功: 距离值(cm)
- 失败: 0 (超时或无回声)

**测量过程**:
1. 发送10μs触发脉冲
2. 等待Echo变高(超时10ms)
3. 启动定时器计时
4. 等待Echo变低(超时40ms)
5. 计算并返回距离

**使用示例**:
```c
uint16_t distance;
distance = Read_Ultrasonic();
if (distance > 0) {
    printf("距离: %d cm\n", distance);
} else {
    printf("测量失败\n");
}
```

## 使用示例

### 基本距离测量

```c
#include "ultrasonic_gpio.h"
#include "UART_XDS_PC.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化模块
    Ultrasonic_Init();
    UART_XDS_PC_InitDefault();
    
    while(1)
    {
        uint16_t distance = Read_Ultrasonic();
        
        if (distance > 0) {
            UART_XDS_PC_DefaultPrintf("距离: %d cm\n", distance);
        } else {
            UART_XDS_PC_DefaultPrintf("测量超时\n");
        }
        
        mspm0_delay_ms(1000);  // 1秒测量一次
    }
}
```

### 距离监控报警

```c
#define MIN_DISTANCE  10  // 最小安全距离(cm)
#define MAX_DISTANCE  200 // 最大有效距离(cm)

void distance_monitor(void)
{
    uint16_t distance = Read_Ultrasonic();
    
    if (distance == 0) {
        UART_XDS_PC_DefaultPrintf("传感器错误\n");
        return;
    }
    
    if (distance < MIN_DISTANCE) {
        UART_XDS_PC_DefaultPrintf("警告: 距离过近 %d cm\n", distance);
        // 触发报警
    } else if (distance > MAX_DISTANCE) {
        UART_XDS_PC_DefaultPrintf("超出检测范围 %d cm\n", distance);
    } else {
        UART_XDS_PC_DefaultPrintf("正常距离: %d cm\n", distance);
    }
}
```

### 多次测量取平均

```c
uint16_t get_average_distance(uint8_t samples)
{
    uint32_t sum = 0;
    uint8_t valid_samples = 0;
    
    for (uint8_t i = 0; i < samples; i++) {
        uint16_t distance = Read_Ultrasonic();
        if (distance > 0) {
            sum += distance;
            valid_samples++;
        }
        mspm0_delay_ms(60);  // 等待60ms再次测量
    }
    
    if (valid_samples > 0) {
        return (uint16_t)(sum / valid_samples);
    } else {
        return 0;  // 所有测量都失败
    }
}
```

## 性能参数

### 测量性能
- **响应时间**: 约38ms (最大距离400cm)
- **最小间隔**: 60ms (推荐测量间隔)
- **精度**: ±3mm
- **重复性**: ±1mm
- **分辨率**: 0.043cm

### 环境影响
- **温度补偿**: 未实现(声速随温度变化)
- **湿度影响**: 轻微影响测量精度
- **风速影响**: 可能影响超声波传播

## 注意事项

### 硬件注意事项
1. **电源要求**: HC-SR04需要5V供电，不能直接用3.3V
2. **信号电平**: Echo输出为5V，需要确保GPIO能承受
3. **布线**: Trig和Echo线要远离高频信号线
4. **安装**: 传感器要水平安装，避免倾斜

### 软件注意事项
1. **测量间隔**: 连续测量间隔至少60ms
2. **超时处理**: 必须处理测量超时情况
3. **环境干扰**: 避免多个超声波传感器同时工作
4. **数据过滤**: 建议对异常数据进行过滤

### 使用限制
1. **角度限制**: 检测角度小于15°
2. **表面要求**: 光滑表面反射效果好
3. **材质影响**: 软材质(布料、海绵)可能吸收超声波
4. **温度影响**: 声速随温度变化(约0.17%/°C)

## 常见问题

### Q1: 测量值不稳定
**原因**: 
- 目标物体表面不平整
- 电源噪声干扰
- 温度变化

**解决方案**:
- 多次测量取平均值
- 改善电源滤波
- 添加软件滤波算法

### Q2: 无法测量到距离(返回0)
**原因**:
- 目标物体太近(<2cm)或太远(>400cm)
- 目标物体角度过大
- 传感器故障

**解决方案**:
- 检查测量距离范围
- 调整传感器角度
- 检查硬件连接

### Q3: 测量精度不够
**原因**:
- 定时器精度限制
- 声速计算误差
- 环境因素影响

**解决方案**:
- 提高定时器频率
- 添加温度补偿
- 多次测量平均

### Q4: 电磁干扰问题
**原因**:
- 信号线布线不当
- 电源纹波过大
- 其他高频设备干扰

**解决方案**:
- 改善PCB布线
- 添加电源滤波
- 远离干扰源

## 调试技巧

### 波形观察
使用示波器观察Trig和Echo信号:
- Trig: 10μs高电平脉冲
- Echo: 高电平持续时间对应距离

### 计算验证
验证距离计算是否正确:
```c
// 例: 100cm距离
// 回声时间 = 100cm / 0.017 = 5882μs
// 定时器计数 = 5882μs / 2.5μs = 2353
```

### 性能测试
```c
void ultrasonic_test(void)
{
    uint32_t start_time, end_time;
    
    mspm0_get_clock_ms(&start_time);
    uint16_t distance = Read_Ultrasonic();
    mspm0_get_clock_ms(&end_time);
    
    UART_XDS_PC_DefaultPrintf("距离: %d cm, 耗时: %d ms\n", 
                              distance, end_time - start_time);
}
```

## 版本历史

| 版本 | 日期 | 修改内容 |
|------|------|----------|
| v1.0 | 2024-01 | 初始版本，基本测距功能 |

## 参考资料

1. [HC-SR04数据手册](https://www.electroschematics.com/hc-sr04-datasheet/)
2. [超声波测距原理](https://en.wikipedia.org/wiki/Ultrasonic_ranging)
3. [MSPM0G3507 GPIO配置指南](https://www.ti.com/product/MSPM0G3507) 