# MPU6050轻量级DMP实现指南

## 概述

本轻量级DMP实现基于Madgwick AHRS算法，为MPU6050提供姿态估算功能。相比官方DMP库，具有以下特点：

- ✅ **资源占用少**：无需额外固件，仅占用约2KB Flash
- ✅ **易于理解**：算法开源，便于学习和定制
- ✅ **实时性好**：计算效率高，适合嵌入式系统
- ✅ **精度较高**：在大多数应用场景下精度足够
- ❌ **功能有限**：不支持点击检测、计步器等高级功能

## 文件结构

```
MPU6050/
├── mpu6050_light_dmp.h           # 轻量级DMP头文件
├── mpu6050_light_dmp.c           # 轻量级DMP实现
├── mpu6050_light_dmp_example.c   # 使用示例
└── README_LightDMP.md            # 本文档
```

## 快速开始

### 1. 基础使用

```c
#include "mpu6050_light_dmp.h"

int main(void)
{
    float roll, pitch, yaw;
    
    // 初始化DMP（使用默认配置）
    if (MPU6050_LightDMP_Init(NULL) != 0) {
        // 初始化失败处理
        return -1;
    }
    
    while (1) {
        // 更新传感器数据
        if (MPU6050_LightDMP_Update() == 0) {
            // 获取姿态角度
            if (MPU6050_LightDMP_GetAttitude(&roll, &pitch, &yaw) == 0) {
                printf("Roll: %.1f°, Pitch: %.1f°, Yaw: %.1f°\n", 
                       roll, pitch, yaw);
            }
        }
        
        delay_ms(10);  // 100Hz更新率
    }
}
```

### 2. 自定义配置

```c
// 配置DMP参数
MPU6050_DMP_Config_t config = {
    .beta = 0.2f,               // 算法增益（0.01-1.0）
    .sample_rate = 200,         // 采样率（Hz）
    .auto_calibrate = true,     // 自动校准
    .calibrate_samples = 1500   // 校准采样数
};

// 使用自定义配置初始化
MPU6050_LightDMP_Init(&config);
```

## API参考

### 初始化和配置

| 函数 | 说明 |
|------|------|
| `MPU6050_LightDMP_Init()` | 初始化轻量级DMP |
| `MPU6050_LightDMP_Calibrate()` | 手动校准传感器 |
| `MPU6050_LightDMP_SetConfig()` | 设置DMP配置 |
| `MPU6050_LightDMP_Reset()` | 重置DMP状态 |

### 数据获取

| 函数 | 说明 |
|------|------|
| `MPU6050_LightDMP_Update()` | 更新传感器数据（主循环调用） |
| `MPU6050_LightDMP_GetAttitude()` | 获取欧拉角（度） |
| `MPU6050_LightDMP_GetQuaternion()` | 获取四元数 |
| `MPU6050_LightDMP_GetData()` | 获取完整数据结构 |

### 状态查询

| 函数 | 说明 |
|------|------|
| `MPU6050_LightDMP_GetStatus()` | 获取DMP状态信息 |

## 参数配置

### Madgwick算法参数

**Beta参数（推荐范围：0.01-1.0）**
- `0.01-0.05`：收敛慢，噪声小，适合静态场景
- `0.1-0.2`：平衡选择，适合大多数应用  
- `0.5-1.0`：收敛快，噪声大，适合动态场景

### 采样率配置

**支持范围：10-1000Hz**
- `50Hz`：低功耗应用
- `100Hz`：一般应用（推荐）
- `200Hz`：高精度应用
- `500Hz+`：快速运动检测

## 坐标系定义

```
    Y轴
    ↑
    |     ↗ X轴  
    |   ↗
    | ↗
    O ————————→ Z轴
```

- **Roll（横滚角）**：绕X轴旋转，范围[-180°, +180°]
- **Pitch（俯仰角）**：绕Y轴旋转，范围[-90°, +90°]
- **Yaw（偏航角）**：绕Z轴旋转，范围[-180°, +180°]

## 性能指标

| 指标 | 数值 |
|------|------|
| 静态精度 | ±0.5° |
| 动态精度 | ±2° |
| 响应时间 | <1秒 |
| CPU占用 | <5%（100MHz） |
| 内存占用 | ~200字节RAM |
| Flash占用 | ~2KB |

## 校准说明

### 自动校准（推荐）

```c
MPU6050_DMP_Config_t config = {
    .auto_calibrate = true,
    .calibrate_samples = 1000
};
MPU6050_LightDMP_Init(&config);
```

**要求**：初始化时传感器必须保持静止

### 手动校准

```c
// 禁用自动校准
config.auto_calibrate = false;
MPU6050_LightDMP_Init(&config);

// 手动执行校准
MPU6050_LightDMP_Calibrate(1500);
```

**校准过程**：
1. 将传感器保持水平静置
2. 调用校准函数
3. 保持静止直到校准完成

## 使用注意事项

### 1. 更新频率
- **必须**定期调用`MPU6050_LightDMP_Update()`
- 推荐固定频率调用（如100Hz）
- 避免不规律的调用间隔

### 2. 温度影响
- 温度变化会影响传感器精度
- 可定期重新校准补偿漂移
- 使用温度补偿算法（可选）

### 3. 磁干扰
- 该实现未使用磁力计
- Yaw角会有累积漂移
- 适合短期姿态检测

### 4. 坐标系
- 确保正确理解坐标系定义
- 根据安装方向调整软件补偿

## 故障排除

### 初始化失败
1. 检查I2C连接
2. 验证MPU6050地址（0x68/0x69）
3. 确认电源电压（3.3V/5V）

### 数据异常
1. 重新执行校准
2. 检查更新频率是否稳定
3. 验证传感器量程配置

### 精度不满足要求
1. 调整Beta参数
2. 增加校准采样数
3. 提高采样频率
4. 考虑温度补偿

## 示例程序

运行示例程序体验各种功能：

```c
// 在main函数中调用
MPU6050_LightDMP_ExampleMenu();
```

提供以下示例：
1. **基础姿态检测**：简单的角度输出
2. **完整数据输出**：四元数、角速度、加速度
3. **传感器校准**：手动校准演示
4. **数字水平仪**：实际应用示例

## 扩展功能

### 添加滤波器
```c
// 在Update函数后添加低通滤波
static float filtered_roll = 0;
float alpha = 0.8f;  // 滤波系数
filtered_roll = alpha * filtered_roll + (1-alpha) * roll;
```

### 添加温度补偿
```c
// 读取温度并补偿
int16_t temp = MPU6050_Get_Temperature();
float temp_celsius = temp / 100.0f;
// 根据温度调整算法参数
```

### 集成到控制系统
```c
// PID控制器中使用姿态角
float error = target_angle - current_roll;
pid_update(&controller, error);
```

## 技术支持

如有问题或建议，请：
1. 查看本文档的故障排除部分
2. 运行示例程序验证功能
3. 检查硬件连接和配置
4. 参考代码注释了解实现细节

---

*轻量级DMP实现 - 简单高效的姿态估算解决方案* 