# 电机驱动模块 (Motor Driver)

## 概述

本模块为MSPM0G3507微控制器提供四轮驱动电机控制功能，基于TB6612FNG双H桥电机驱动芯片实现。支持四个独立电机的速度和方向控制，适用于智能小车、机器人等应用。

## 硬件连接

### 系统架构
- **MCU**: MSPM0G3507
- **驱动芯片**: 2x TB6612FNG (每个控制2个电机)
- **电机**: 4个直流减速电机
- **PWM频率**: 10kHz (32MHz/3200)

### 引脚连接表

#### TB6612驱动板 #1 (前轮控制)
| TB6612引脚 | MCU引脚 | 功能 | 说明 |
|------------|---------|------|------|
| PWMA | PB4 | PWM0_C0 | 前左电机PWM控制 |
| AIN1 | PB5 | GPIO | 前左电机方向控制1 |
| AIN2 | PB11 | GPIO | 前左电机方向控制2 |
| PWMB | PB1 | PWM0_C1 | 前右电机PWM控制 |
| BIN1 | PB10 | GPIO | 前右电机方向控制1 |
| BIN2 | PA14 | GPIO | 前右电机方向控制2 |
| STBY | PB7 | GPIO | 待机控制 |

#### TB6612驱动板 #2 (后轮控制)
| TB6612引脚 | MCU引脚 | 功能 | 说明 |
|------------|---------|------|------|
| PWMA | PA28 | PWM1_C0 | 后左电机PWM控制 |
| AIN1 | PA7 | GPIO | 后左电机方向控制1 |
| AIN2 | PA12 | GPIO | 后左电机方向控制2 |
| PWMB | PA31 | PWM1_C1 | 后右电机PWM控制 |
| BIN1 | PA24 | GPIO | 后右电机方向控制1 |
| BIN2 | PA17 | GPIO | 后右电机方向控制2 |
| STBY | PB7 | GPIO | 待机控制 |

#### 电源连接
| 引脚 | 连接 | 电压 | 说明 |
|------|------|------|------|
| VCC | 3.3V | 3.3V | MCU逻辑电源 |
| VM | 电机电源+ | 6V-12V | 电机驱动电源 |
| GND | 公共地 | 0V | 所有地线连接 |

#### 电机连接
| 电机位置 | TB6612输出 | 连接说明 |
|----------|------------|----------|
| 前左电机 | Driver#1: AO1, AO2 | 红线接AO1，黑线接AO2 |
| 前右电机 | Driver#1: BO1, BO2 | 红线接BO1，黑线接BO2 |
| 后左电机 | Driver#2: AO1, AO2 | 红线接AO1，黑线接AO2 |
| 后右电机 | Driver#2: BO1, BO2 | 红线接BO1，黑线接BO2 |

## API参考

### 数据类型

#### motor_direction_t
```c
typedef enum {
    MOTOR_DIRECTION_FORWARD = 0,    // 正转
    MOTOR_DIRECTION_BACKWARD = 1,   // 反转
    MOTOR_DIRECTION_BRAKE = 2,      // 制动
    MOTOR_DIRECTION_COAST = 3       // 惯性滑行
} motor_direction_t;
```

#### motor_channel_t
```c
typedef enum {
    MOTOR_CHANNEL_LEFT = 0,         // 左侧电机组 (前左+后左)
    MOTOR_CHANNEL_RIGHT = 1         // 右侧电机组 (前右+后右)
} motor_channel_t;
```

### 常量定义

```c
#define MOTOR_PWM_PERIOD        3200    // PWM周期
#define MOTOR_PWM_MIN_DUTY      0       // 最小占空比
#define MOTOR_PWM_MAX_DUTY      3200    // 最大占空比
#define MOTOR_PWM_50_PERCENT    1600    // 50%占空比
```

### 初始化函数

#### motor_init()
```c
void motor_init(void);
```
**功能**: 初始化电机驱动系统
- 设置所有PWM通道为0占空比
- 启动PWM定时器
- 清除所有GPIO控制引脚
- 重置内部状态变量

**调用时机**: 系统启动时调用一次

**示例**:
```c
motor_init();
```

### 系统控制函数

#### motor_enable_system()
```c
void motor_enable_system(void);
```
**功能**: 启用电机系统 (STBY=HIGH)
**说明**: 设置TB6612的STBY引脚为高电平，允许电机运行

#### motor_disable_system()
```c
void motor_disable_system(void);
```
**功能**: 禁用电机系统 (STBY=LOW)
**说明**: 设置TB6612的STBY引脚为低电平，强制停止所有电机

#### motor_is_system_enabled()
```c
bool motor_is_system_enabled(void);
```
**返回**: true=系统已启用, false=系统已禁用

### 基础控制函数

#### motor_set_speed()
```c
void motor_set_speed(motor_channel_t channel, motor_direction_t direction, uint16_t speed);
```
**功能**: 设置指定通道电机的速度和方向
**参数**:
- `channel`: 电机通道 (LEFT/RIGHT)
- `direction`: 运动方向 (FORWARD/BACKWARD/BRAKE/COAST)
- `speed`: 速度值 (0-3200)

#### motor_set_left_speed()
```c
void motor_set_left_speed(motor_direction_t direction, uint16_t speed);
```
**功能**: 设置左侧电机速度 (前左+后左)

#### motor_set_right_speed()
```c
void motor_set_right_speed(motor_direction_t direction, uint16_t speed);
```
**功能**: 设置右侧电机速度 (前右+后右)

### 运动控制函数

#### motor_move_forward()
```c
void motor_move_forward(uint16_t speed);
```
**功能**: 四轮前进
**参数**: `speed` - 前进速度 (0-3200)

#### motor_move_backward()
```c
void motor_move_backward(uint16_t speed);
```
**功能**: 四轮后退
**参数**: `speed` - 后退速度 (0-3200)

#### motor_turn_left()
```c
void motor_turn_left(uint16_t speed);
```
**功能**: 原地左转 (左轮后退，右轮前进)
**参数**: `speed` - 转向速度 (0-3200)

#### motor_turn_right()
```c
void motor_turn_right(uint16_t speed);
```
**功能**: 原地右转 (左轮前进，右轮后退)
**参数**: `speed` - 转向速度 (0-3200)

#### motor_stop()
```c
void motor_stop(void);
```
**功能**: 停止所有电机 (惯性滑行)

#### motor_brake_all()
```c
void motor_brake_all(void);
```
**功能**: 制动所有电机 (立即停止)

#### motor_coast_all()
```c
void motor_coast_all(void);
```
**功能**: 所有电机惯性滑行

### PWM控制函数

#### motor_set_pwm_duty()
```c
void motor_set_pwm_duty(uint8_t channel, uint16_t duty);
```
**功能**: 设置指定PWM通道的占空比
**参数**:
- `channel`: PWM通道 (0-3)
  - 0: PWM0_C0 (前左+后左)
  - 1: PWM0_C1 (前右+后右)  
  - 2: PWM1_C0 (后左独立控制)
  - 3: PWM1_C1 (后右独立控制)
- `duty`: 占空比值 (0-3200)

#### motor_get_pwm_duty()
```c
uint16_t motor_get_pwm_duty(uint8_t channel);
```
**功能**: 获取指定PWM通道的当前占空比
**返回**: 当前占空比值 (0-3200)

## 使用示例

### 基础使用
```c
#include "motor.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 电机驱动初始化
    motor_init();
    motor_enable_system();
    
    // 前进运动
    motor_move_forward(1600);  // 50%速度前进
    delay_ms(2000);
    
    // 左转
    motor_turn_left(1200);     // 左转
    delay_ms(1000);
    
    // 停止
    motor_stop();
    
    return 0;
}
```

### 精确控制示例
```c
// 左右轮差速转向
motor_set_left_speed(MOTOR_DIRECTION_FORWARD, 800);   // 左轮慢速前进
motor_set_right_speed(MOTOR_DIRECTION_FORWARD, 1600); // 右轮快速前进
delay_ms(1000);

// 紧急制动
motor_brake_all();
delay_ms(500);

// 检查系统状态
if (motor_is_system_enabled()) {
    printf("Motor system is running\n");
}
```

### 速度渐变示例
```c
// 逐渐加速
for (uint16_t speed = 0; speed <= 2400; speed += 100) {
    motor_move_forward(speed);
    delay_ms(100);
}

// 逐渐减速
for (uint16_t speed = 2400; speed > 0; speed -= 100) {
    motor_move_forward(speed);
    delay_ms(100);
}

motor_stop();
```

## 注意事项

1. **电源要求**:
   - MCU逻辑电源: 3.3V
   - 电机驱动电源: 6V-12V
   - 必须共地，但电源分离

2. **安全使用**:
   - 使用前必须调用 `motor_init()`
   - 在电机运行前调用 `motor_enable_system()`
   - 紧急情况下可调用 `motor_disable_system()` 立即停止

3. **性能优化**:
   - PWM频率: 10kHz，平衡了效率和噪声
   - 占空比范围: 0-3200，提供精确的速度控制
   - 支持四轮独立控制，可实现复杂运动模式

4. **硬件注意**:
   - TB6612在大电流时需要散热
   - 电机电源端建议加滤波电容
   - 如电机转向错误，可交换电机线序

5. **调试建议**:
   - 使用 `motor_get_pwm_duty()` 检查PWM输出
   - 通过 `motor_is_system_enabled()` 检查系统状态
   - 先在低速下测试，确认方向正确后再提高速度

## 版本历史

- **V1.0**: 基础电机控制功能
- **V2.0**: 增加四轮独立控制
- **V2.1**: 优化PWM控制逻辑
- **V2.2**: 完善API文档和使用示例 