# OLED 显示模块 (SH1106)

## 模块概述

基于 SH1106 控制器的 128x64 单色 OLED 显示屏驱动模块，支持 SPI 通信协议。提供丰富的图形绘制功能，包括文字显示、图形绘制、动画效果等。

## 硬件规格

- **显示控制器**: SH1106
- **分辨率**: 128×64 像素
- **显示色彩**: 单色 (白/黄/蓝等)
- **通信接口**: SPI (7线)
- **工作电压**: 3.3V
- **显示面积**: 可视区域约 1.3 英寸

## 引脚连接

| OLED引脚 | MSPM0G3507引脚 | 功能描述 |
|----------|---------------|----------|
| VCC | 3.3V | 电源正极 |
| GND | GND | 电源负极 |
| SCL | PB9 | SPI时钟线 |
| SDA | PB15 | SPI数据线 |
| CS | PB6 | 片选信号 |
| RES | PB0 | 复位信号 |

## 功能特性

### 基本显示功能
- **像素控制**: 单像素点亮/熄灭
- **区域清除**: 全屏或指定区域清除
- **对比度调节**: 0-255级对比度控制
- **显示开关**: 软件控制显示开关

### 文字显示
- **字体支持**: 6x8、8x16 等多种字体
- **字符编码**: ASCII 字符集
- **显示位置**: 按页(8像素高)和列定位
- **字符串显示**: 支持多行文字显示

### 图形绘制
- **直线绘制**: 任意两点间直线
- **矩形绘制**: 空心和实心矩形
- **像素操作**: 设置、清除、反转像素
- **位图显示**: 自定义位图图像显示

## API 接口

### 初始化函数
```c
void SH1106_Init(void);                    // 初始化OLED显示器
void SH1106_Reset(void);                   // 硬件复位
```

### 基本控制
```c
void SH1106_DisplayOn(void);               // 开启显示
void SH1106_DisplayOff(void);              // 关闭显示
void SH1106_SetContrast(uint8_t contrast); // 设置对比度
void SH1106_InvertDisplay(bool invert);    // 反转显示
```

### 显示操作
```c
void SH1106_Clear(void);                   // 清除显示缓冲区
void SH1106_ClearImmediate(void);          // 立即清除显示
void SH1106_Display(void);                 // 刷新显示
void SH1106_SetCursor(uint8_t x, uint8_t page); // 设置光标位置
```

### 像素操作
```c
void SH1106_SetPixel(uint8_t x, uint8_t y, uint8_t color);  // 设置像素
```

### 文字显示
```c
void SH1106_DrawChar(uint8_t x, uint8_t page, char ch, sh1106_font_size_t font_size);
void SH1106_DrawString(uint8_t x, uint8_t page, const char *str, sh1106_font_size_t font_size);
```

### 图形绘制
```c
void SH1106_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t color);
void SH1106_DrawRectangle(uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t color);
void SH1106_FillRectangle(uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t color);
```

## 使用示例

### 基本初始化
```c
#include "sh1106.h"

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化OLED
    SH1106_Init();
    
    // 清屏
    SH1106_Clear();
    
    // 显示文字
    SH1106_DrawString(0, 0, "Hello World!", FONT_SIZE_6x8);
    
    // 刷新显示
    SH1106_Display();
    
    while(1) {
        // 主循环
    }
}
```

### 图形绘制示例
```c
void DrawGraphicsDemo(void)
{
    SH1106_Clear();
    
    // 绘制标题
    SH1106_DrawString(20, 0, "Graphics Demo", FONT_SIZE_6x8);
    
    // 绘制直线
    SH1106_DrawLine(10, 20, 100, 20, SH1106_WHITE);
    SH1106_DrawLine(10, 30, 100, 50, SH1106_WHITE);
    
    // 绘制矩形
    SH1106_DrawRectangle(20, 35, 30, 20, SH1106_WHITE);
    
    // 绘制填充矩形
    SH1106_FillRectangle(60, 40, 20, 15, SH1106_WHITE);
    
    // 刷新显示
    SH1106_Display();
}
```

### 动画效果示例
```c
void AnimationDemo(void)
{
    for(int x = 0; x < 120; x += 2) {
        SH1106_Clear();
        
        // 移动的点
        SH1106_SetPixel(x, 30, SH1106_WHITE);
        SH1106_SetPixel(x+1, 30, SH1106_WHITE);
        
        // 进度条
        SH1106_DrawRectangle(10, 50, 100, 6, SH1106_WHITE);
        uint8_t progress = (x * 98) / 120;
        for(uint8_t i = 0; i < progress; i++) {
            for(uint8_t j = 0; j < 4; j++) {
                SH1106_SetPixel(11 + i, 51 + j, SH1106_WHITE);
            }
        }
        
        SH1106_Display();
        delay_cycles(500000); // 延时
    }
}
```

## 配置说明

### SPI 配置
```c
// SPI配置 (在 empty.syscfg 中)
SPI1.$name = "SPI_OLED";
SPI1.direction = "PICO";
SPI1.enableCDMode = true;
SPI1.targetBitRate = 6000000;  // 6MHz时钟
```

### GPIO 配置
```c
// 复位引脚配置
GPIO11.$name = "GPIO_OLED";
GPIO11.associatedPins[0].$name = "PIN_RES";
GPIO11.associatedPins[0].pin.$assign = "PB0";
```

## 性能参数

- **SPI 频率**: 最高 10MHz（实测没有这么高，6MHZ是我测试的最高的，再高会丢失像素）
- **刷新率**: 约 60Hz (全屏刷新)
- **响应时间**: < 1ms
- **功耗**: 显示开启时约 20mA，关闭时 < 1mA

## 注意事项

### 硬件连接
1. 确保电源电压为 3.3V，不可使用 5V
2. SPI 线路要求短而直，避免干扰
3. 复位引脚必须正确连接

### 软件使用
1. 初始化前必须先配置 SPI 和 GPIO
2. 显示数据需要调用 `SH1106_Display()` 才能生效
3. 频繁刷新可能导致闪烁，建议合理控制刷新频率

### 调试技巧
1. 如果显示异常，检查 SPI 时序和电源
2. 可通过设置不同对比度观察显示效果
3. 使用逻辑分析仪检查 SPI 信号质量

## 常见问题

**Q: 显示屏无显示？**
A: 检查电源连接、SPI配置、复位信号

**Q: 显示内容错乱？**
A: 检查SPI时钟频率设置，降低到1-6MHz

**Q: 显示对比度太低？**
A: 调用 `SH1106_SetContrast(255)` 设置最高对比度

**Q: 动画显示卡顿？**
A: 减少单次刷新的内容量，优化绘制算法

## 版本历史

- **v1.0**: 基本显示功能实现
- **v1.1**: 添加图形绘制功能
- **v1.2**: 优化刷新性能，添加动画支持 