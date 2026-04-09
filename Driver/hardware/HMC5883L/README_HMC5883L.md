# HMC5883L 三轴磁力计驱动模块使用指南

## 简介

本驱动模块提供了对霍尼韦尔HMC5883L三轴磁力计传感器的完整支持。HMC5883L是一款低成本、高精度的电子罗盘芯片，能够检测微弱地磁场，提供方向和航向信息。

## 硬件连接

HMC5883L使用I2C接口与MCU进行通信，需要连接以下引脚：

- `SCL`: 连接到微控制器I2C时钟线 (MSPM0G3507 GPIOA.31)
- `SDA`: 连接到微控制器I2C数据线 (MSPM0G3507 GPIOA.28)
- `DRDY`: 数据就绪引脚，可选连接 (MSPM0G3507 GPIOB.24)
- `VDD`: 连接到3.3V电源
- `GND`: 连接到地

## 功能特性

- 初始化与通信测试
- 读取三轴磁场数据
- 计算磁航向角(电子罗盘)
- 硬件自检和校准功能
- 支持不同采样率和增益设置
- 支持磁偏角校正

## 软件使用

### 初始化

```c
// 引入头文件
#include "HMC5883L.h"

// 在系统初始化时调用
if(HMC5883L_Init() == HMC5883L_OK) {
    // 初始化成功
} else {
    // 初始化失败，处理错误
}

// 设置当地磁偏角（可选，根据地理位置不同而不同）
HMC5883L_SetDeclination(4.0f); // 例如：北京地区大约为4度
```

### 基本读取数据

```c
HMC5883L_Data_t mag_data;

// 读取磁场数据并计算航向角
if(HMC5883L_ReadMag(&mag_data) == HMC5883L_OK) {
    // 使用读取到的数据
    float heading = mag_data.heading;   // 航向角（度，0-360）
    float mag_x = mag_data.mag_x;       // X轴磁场强度（高斯）
    float mag_y = mag_data.mag_y;       // Y轴磁场强度（高斯）
    float mag_z = mag_data.mag_z;       // Z轴磁场强度（高斯）
    
    // 打印或处理数据
    printf("航向角: %.1f°, 磁场强度(mG): X=%.1f, Y=%.1f, Z=%.1f\n", 
           heading, mag_x*1000, mag_y*1000, mag_z*1000);
}
```

### 高级配置

```c
// 创建自定义配置
HMC5883L_Config_t custom_config = {
    .samples = HMC5883L_SAMPLES_8,           // 每次测量8个样本
    .dataRate = HMC5883L_DATARATE_30,        // 输出速率30Hz
    .gain = HMC5883L_GAIN_1090,              // 增益设置±1.3Ga
    .measureMode = HMC5883L_MODE_CONTINUOUS, // 连续测量模式
    .highSpeed = true,                       // 高速I2C模式
    .declination = 4.0f                      // 磁偏角校正（度）
};

// 应用配置
HMC5883L_SetConfig(&custom_config);
```

### 校准传感器

```c
// 执行传感器校准（包括自测）
if(HMC5883L_Calibrate() == HMC5883L_OK) {
    printf("校准成功\n");
} else {
    printf("校准失败，请检查连接\n");
}
```

### 中断处理

如果连接了DRDY数据就绪引脚，在对应的GPIO中断处理函数中调用：

```c
void GPIOB_IRQHandler(void)
{
    // 检查是否是HMC5883L的DRDY引脚产生的中断
    if (DL_GPIO_getEnabledInterruptStatus(GPIO_HMC5883L_PORT, GPIO_HMC5883L_PIN_DRDY_PIN)) {
        // 清除中断标志
        DL_GPIO_clearInterruptStatus(GPIO_HMC5883L_PORT, GPIO_HMC5883L_PIN_DRDY_PIN);
        
        // 调用HMC5883L中断处理函数
        HMC5883L_DRDY_Handler();
        
        // 可以在这里直接读取新数据
        // HMC5883L_Data_t mag_data;
        // HMC5883L_ReadMag(&mag_data);
    }
}
```

## 常用应用场景

1. **电子罗盘**：通过`mag_data.heading`可直接获取以北为参考的航向角
2. **方向导航**：结合GPS定位系统，提供导航功能
3. **姿态检测**：与加速度计和陀螺仪结合，增强姿态估计精度
4. **金属检测**：检测周围金属物体带来的磁场变化

## 注意事项

1. 使用前确保I2C总线已正确初始化(I2C_HMC5883L_INST)
2. 避免将传感器放置在强磁场环境或靠近金属物体
3. 首次使用建议进行校准(HMC5883L_Calibrate)，提高精度
4. 如果遇到数据异常，可以尝试重新初始化或调整增益设置
5. 航向角计算已考虑磁偏角校正，使用前请设置当地的磁偏角值

## 参数说明

### 采样率选项

| 宏定义 | 采样率 |
|-------|-------|
| HMC5883L_DATARATE_0_75 | 0.75 Hz |
| HMC5883L_DATARATE_1_5 | 1.5 Hz |
| HMC5883L_DATARATE_3 | 3 Hz |
| HMC5883L_DATARATE_7_5 | 7.5 Hz |
| HMC5883L_DATARATE_15 | 15 Hz (默认) |
| HMC5883L_DATARATE_30 | 30 Hz |
| HMC5883L_DATARATE_75 | 75 Hz |

### 增益选项

| 宏定义 | 测量范围 | 分辨率 |
|-------|---------|-------|
| HMC5883L_GAIN_1370 | ±0.88 Ga | 0.73 mG/LSB |
| HMC5883L_GAIN_1090 | ±1.3 Ga | 0.92 mG/LSB (默认) |
| HMC5883L_GAIN_820 | ±1.9 Ga | 1.22 mG/LSB |
| HMC5883L_GAIN_660 | ±2.5 Ga | 1.52 mG/LSB |
| HMC5883L_GAIN_440 | ±4.0 Ga | 2.27 mG/LSB |
| HMC5883L_GAIN_390 | ±4.7 Ga | 2.56 mG/LSB |
| HMC5883L_GAIN_330 | ±5.6 Ga | 3.03 mG/LSB |
| HMC5883L_GAIN_230 | ±8.1 Ga | 4.35 mG/LSB | 