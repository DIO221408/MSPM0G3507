# MPU6050 六轴传感器模块

## 模块概述

MPU6050 是一款集成了3轴陀螺仪和3轴加速度计的六轴运动处理器，通过 I2C 接口与主控通信。支持运动感知、姿态检测、步数计算等多种应用。内置数字运动处理器(DMP)可进行复杂的运动融合计算。

## 硬件规格

- **传感器类型**: 6轴 MEMS (3轴陀螺仪 + 3轴加速度计)
- **通信接口**: I2C (最高400kHz)
- **工作电压**: 2.375V - 3.46V
- **陀螺仪范围**: ±250, ±500, ±1000, ±2000 °/sec
- **加速度计范围**: ±2g, ±4g, ±8g, ±16g
- **内置温度传感器**: -40°C to +85°C
- **16位ADC**: 高精度数据输出

## 引脚连接

| MPU6050引脚 | MSPM0G3507引脚 | 功能描述 |
|-------------|---------------|----------|
| VCC | 3.3V | 电源正极 |
| GND | GND | 电源负极 |
| SCL | PB2 | I2C时钟线 |
| SDA | PB3 | I2C数据线 |
| INT | PA13 | 中断输出(可选) |
| AD0 | GND | I2C地址选择(接地=0x68) |

## 功能特性

### 传感器功能
- **3轴陀螺仪**: 角速度测量，支持多档量程
- **3轴加速度计**: 线性加速度测量，重力感应
- **温度传感器**: 内置温度补偿
- **数字滤波**: 可编程数字低通滤波器

### 数据处理
- **16位精度**: 高精度ADC转换
- **可编程采样率**: 4Hz - 8kHz
- **运动检测**: 硬件运动阈值检测
- **零点校准**: 自动零点偏移校准

### DMP功能
- **姿态融合**: 四元数姿态解算
- **重力矢量**: 重力方向计算
- **线性加速度**: 去除重力影响的线性加速度
- **步数计算**: 内置计步算法

## API 接口

### 初始化函数
```c
uint8_t MPU6050_Init(void);                    // 初始化MPU6050
uint8_t MPU6050_Test_Connection(void);         // 测试连接
uint8_t MPU6050_Reset(void);                   // 软件复位
```

### 配置函数
```c
uint8_t MPU6050_Set_Gyro_FSR(uint8_t fsr);     // 设置陀螺仪量程
uint8_t MPU6050_Set_Accel_FSR(uint8_t fsr);    // 设置加速度计量程
uint8_t MPU6050_Set_LPF(uint16_t lpf);         // 设置低通滤波器
uint8_t MPU6050_Set_Rate(uint16_t rate);       // 设置采样率
uint8_t MPU6050_Set_FIFO(uint8_t sens);        // 配置FIFO
```

### 数据读取
```c
uint8_t MPU6050_Read_All_Data(MPU6050_Data_t *data);                    // 读取全部数据
uint8_t MPU6050_Get_Accelerometer(int16_t *ax, int16_t *ay, int16_t *az); // 读取加速度
uint8_t MPU6050_Get_Gyroscope(int16_t *gx, int16_t *gy, int16_t *gz);    // 读取陀螺仪
int16_t MPU6050_Get_Temperature(void);                                   // 读取温度
```

### 低级I2C操作
```c
uint8_t MPU6050_Write_Byte(uint8_t reg, uint8_t data);     // 写单字节
uint8_t MPU6050_Read_Byte(uint8_t reg);                    // 读单字节
uint8_t MPU6050_Write_Len(uint8_t reg, uint8_t len, uint8_t *buf); // 写多字节
uint8_t MPU6050_Read_Len(uint8_t reg, uint8_t len, uint8_t *buf);  // 读多字节
```

## 数据结构

### 主数据结构
```c
typedef struct {
    int16_t accel_x;    // 加速度X轴原始数据
    int16_t accel_y;    // 加速度Y轴原始数据
    int16_t accel_z;    // 加速度Z轴原始数据
    int16_t temp;       // 温度原始数据
    int16_t gyro_x;     // 陀螺仪X轴原始数据
    int16_t gyro_y;     // 陀螺仪Y轴原始数据
    int16_t gyro_z;     // 陀螺仪Z轴原始数据
} MPU6050_Data_t;
```

### 配置结构
```c
typedef struct {
    uint8_t gyro_fsr;     // 陀螺仪量程
    uint8_t accel_fsr;    // 加速度计量程
    uint16_t sample_rate; // 采样率 (Hz)
    uint16_t lpf_freq;    // 低通滤波频率 (Hz)
} MPU6050_Config_t;
```

## 使用示例

### 基本初始化
```c
#include "mpu6050.h"

int main(void)
{
    MPU6050_Data_t mpu_data;
    
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化MPU6050
    if(MPU6050_Init() == 0) {
        printf("MPU6050 初始化成功\n");
    } else {
        printf("MPU6050 初始化失败\n");
        while(1);
    }
    
    // 测试连接
    if(MPU6050_Test_Connection() == 0) {
        printf("MPU6050 连接正常\n");
    }
    
    // 配置传感器
    MPU6050_Set_Gyro_FSR(MPU_GYRO_FSR_2000DPS);   // ±2000°/s
    MPU6050_Set_Accel_FSR(MPU_ACCEL_FSR_2G);      // ±2g
    MPU6050_Set_Rate(100);                         // 100Hz采样率
    
    while(1) {
        // 读取传感器数据
        if(MPU6050_Read_All_Data(&mpu_data) == 0) {
            printf("Accel: X=%d, Y=%d, Z=%d\n", 
                   mpu_data.accel_x, mpu_data.accel_y, mpu_data.accel_z);
            printf("Gyro: X=%d, Y=%d, Z=%d\n", 
                   mpu_data.gyro_x, mpu_data.gyro_y, mpu_data.gyro_z);
            printf("Temp: %d\n", mpu_data.temp);
        }
        
        delay_cycles(3200000); // 100ms延时
    }
}
```

### 数据处理示例
```c
void MPU6050_ProcessData(void)
{
    MPU6050_Data_t raw_data;
    float accel_g[3], gyro_dps[3], temperature;
    
    // 读取原始数据
    MPU6050_Read_All_Data(&raw_data);
    
    // 转换加速度数据 (±2g量程)
    accel_g[0] = (float)raw_data.accel_x / 16384.0f;  // X轴加速度(g)
    accel_g[1] = (float)raw_data.accel_y / 16384.0f;  // Y轴加速度(g)
    accel_g[2] = (float)raw_data.accel_z / 16384.0f;  // Z轴加速度(g)
    
    // 转换陀螺仪数据 (±2000°/s量程)
    gyro_dps[0] = (float)raw_data.gyro_x / 16.4f;     // X轴角速度(°/s)
    gyro_dps[1] = (float)raw_data.gyro_y / 16.4f;     // Y轴角速度(°/s)
    gyro_dps[2] = (float)raw_data.gyro_z / 16.4f;     // Z轴角速度(°/s)
    
    // 转换温度数据
    temperature = (float)raw_data.temp / 340.0f + 36.53f; // 温度(°C)
    
    // 计算加速度模长
    float accel_magnitude = sqrtf(accel_g[0]*accel_g[0] + 
                                  accel_g[1]*accel_g[1] + 
                                  accel_g[2]*accel_g[2]);
    
    // 计算倾斜角度
    float pitch = atan2f(accel_g[0], sqrtf(accel_g[1]*accel_g[1] + accel_g[2]*accel_g[2])) * 180.0f / M_PI;
    float roll = atan2f(accel_g[1], sqrtf(accel_g[0]*accel_g[0] + accel_g[2]*accel_g[2])) * 180.0f / M_PI;
    
    printf("Accel: %.2fg, %.2fg, %.2fg\n", accel_g[0], accel_g[1], accel_g[2]);
    printf("Gyro: %.2f°/s, %.2f°/s, %.2f°/s\n", gyro_dps[0], gyro_dps[1], gyro_dps[2]);
    printf("Temp: %.1f°C\n", temperature);
    printf("Pitch: %.1f°, Roll: %.1f°\n", pitch, roll);
}
```

### 运动检测示例
```c
void MPU6050_MotionDetection(void)
{
    static float accel_prev[3] = {0};
    MPU6050_Data_t data;
    float accel_g[3];
    float motion_threshold = 0.5f; // 运动阈值 (g)
    
    MPU6050_Read_All_Data(&data);
    
    // 转换为g值
    accel_g[0] = (float)data.accel_x / 16384.0f;
    accel_g[1] = (float)data.accel_y / 16384.0f;
    accel_g[2] = (float)data.accel_z / 16384.0f;
    
    // 计算加速度变化
    float delta_x = fabsf(accel_g[0] - accel_prev[0]);
    float delta_y = fabsf(accel_g[1] - accel_prev[1]);
    float delta_z = fabsf(accel_g[2] - accel_prev[2]);
    
    // 检测运动
    if(delta_x > motion_threshold || 
       delta_y > motion_threshold || 
       delta_z > motion_threshold) {
        printf("检测到运动!\n");
    }
    
    // 保存当前值
    accel_prev[0] = accel_g[0];
    accel_prev[1] = accel_g[1];
    accel_prev[2] = accel_g[2];
}
```

## 配置说明

### I2C配置
```c
// I2C配置 (在 empty.syscfg 中)
I2C1.$name = "I2C_MPU6050";
I2C1.basicEnableController = true;
I2C1.basicControllerStandardBusSpeed = "Fast";  // 400kHz
I2C1.peripheral.$assign = "I2C1";
I2C1.peripheral.sdaPin.$assign = "PB3";
I2C1.peripheral.sclPin.$assign = "PB2";
```

### 中断配置
```c
// 中断引脚配置
GPIO9.$name = "GPIO_MPU6050";
GPIO9.associatedPins[0].$name = "PIN_INT";
GPIO9.associatedPins[0].direction = "INPUT";
GPIO9.associatedPins[0].interruptEn = true;
GPIO9.associatedPins[0].polarity = "FALL";     // 下降沿触发
GPIO9.associatedPins[0].pin.$assign = "PA13";
```

## 寄存器配置

### 常用寄存器地址
- **WHO_AM_I**: 0x75 (返回0x68确认设备)
- **PWR_MGMT_1**: 0x6B (电源管理)
- **GYRO_CONFIG**: 0x1B (陀螺仪配置)
- **ACCEL_CONFIG**: 0x1C (加速度计配置)
- **CONFIG**: 0x1A (数字滤波配置)
- **SMPLRT_DIV**: 0x19 (采样率分频)

### 量程配置表

#### 陀螺仪量程
| 配置值 | 量程 | 分辨率 |
|--------|------|--------|
| 0 | ±250°/s | 131 LSB/(°/s) |
| 1 | ±500°/s | 65.5 LSB/(°/s) |
| 2 | ±1000°/s | 32.8 LSB/(°/s) |
| 3 | ±2000°/s | 16.4 LSB/(°/s) |

#### 加速度计量程
| 配置值 | 量程 | 分辨率 |
|--------|------|--------|
| 0 | ±2g | 16384 LSB/g |
| 1 | ±4g | 8192 LSB/g |
| 2 | ±8g | 4096 LSB/g |
| 3 | ±16g | 2048 LSB/g |

## 性能参数

- **I2C频率**: 最高400kHz
- **采样率**: 4Hz - 8kHz (可配置)
- **陀螺仪噪声**: 0.05 °/s/√Hz
- **加速度计噪声**: 400 μg/√Hz
- **功耗**: 正常模式 3.9mA，睡眠模式 6μA
- **启动时间**: 100ms (陀螺仪稳定)

## 校准方法

### 零点校准
```c
void MPU6050_Calibrate(void)
{
    int32_t accel_sum[3] = {0};
    int32_t gyro_sum[3] = {0};
    MPU6050_Data_t data;
    
    printf("开始校准，请保持设备静止...\n");
    
    // 采集1000次数据
    for(int i = 0; i < 1000; i++) {
        MPU6050_Read_All_Data(&data);
        
        accel_sum[0] += data.accel_x;
        accel_sum[1] += data.accel_y;
        accel_sum[2] += data.accel_z;
        
        gyro_sum[0] += data.gyro_x;
        gyro_sum[1] += data.gyro_y;
        gyro_sum[2] += data.gyro_z;
        
        delay_cycles(160000); // 5ms延时
    }
    
    // 计算偏移值
    int16_t accel_offset[3], gyro_offset[3];
    accel_offset[0] = accel_sum[0] / 1000;
    accel_offset[1] = accel_sum[1] / 1000;
    accel_offset[2] = accel_sum[2] / 1000 - 16384; // Z轴减去重力加速度
    
    gyro_offset[0] = gyro_sum[0] / 1000;
    gyro_offset[1] = gyro_sum[1] / 1000;
    gyro_offset[2] = gyro_sum[2] / 1000;
    
    printf("校准完成\n");
    printf("Accel偏移: %d, %d, %d\n", accel_offset[0], accel_offset[1], accel_offset[2]);
    printf("Gyro偏移: %d, %d, %d\n", gyro_offset[0], gyro_offset[1], gyro_offset[2]);
}
```

## 注意事项

### 硬件注意事项
1. **电源电压**: 确保VCC为3.3V，不要超过3.46V
2. **I2C上拉**: SCL和SDA需要4.7kΩ上拉电阻
3. **去耦电容**: VCC附近加0.1μF去耦电容
4. **安装方向**: 注意传感器坐标系与应用坐标系的对应关系

### 软件注意事项
1. **初始化时间**: 上电后需等待100ms再初始化
2. **温度影响**: 温度变化会影响零点，需要定期校准
3. **采样率**: 高采样率会增加功耗和数据处理负担
4. **数据范围**: 注意数据溢出，合理选择量程

### 调试技巧
1. **连接测试**: 先用示波器或逻辑分析仪检查I2C通信
2. **寄存器验证**: 读取WHO_AM_I寄存器确认设备连接
3. **数据合理性**: 检查静止时的数据是否在合理范围内
4. **温度监控**: 监控温度数据判断传感器工作状态

## 常见问题

**Q: 初始化失败？**
A: 检查I2C连接、上拉电阻、电源电压

**Q: 数据读取为0？**
A: 检查I2C地址、时序、电源管理寄存器配置

**Q: 数据漂移严重？**
A: 进行零点校准，检查温度影响

**Q: 角度计算不准？**
A: 使用互补滤波或卡尔曼滤波算法融合加速度和陀螺仪数据

**Q: 功耗过大？**
A: 使用睡眠模式，降低采样率，关闭不需要的功能

## 高级应用

### 姿态解算
使用四元数进行姿态融合计算，获得准确的三维姿态信息。

### 步数计算
基于加速度数据分析步态特征，实现准确的计步功能。

### 手势识别
通过机器学习算法识别特定的手势和动作模式。

### 振动检测
监控设备的振动状态，用于工业设备状态监测。

## 版本历史

- **v1.0**: 基本I2C通信和数据读取功能
- **v1.1**: 添加DMP支持和姿态解算
- **v1.2**: 优化校准算法和滤波功能 