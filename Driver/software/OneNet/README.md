# OneNet 云平台接口模块

## 模块概述

OneNet 数据封装库是基于中国移动 OneNet 物联网平台的数据上传接口，提供标准化的 JSON 数据格式封装功能。支持多种数据类型的上传，包括基本数据类型、数组、结构体等，符合 OneNet 平台的数据规范要求。

## 功能特性

### 数据类型支持
- **基本类型**: bool、int32、float、string、enum
- **复合类型**: array、bitmap、struct
- **时间戳**: 自动或手动时间戳
- **消息ID**: 自动递增的消息标识

### 消息类型
- **属性上报**: 设备属性数据上传
- **事件上报**: 设备事件通知
- **服务响应**: 云端服务调用响应

### 平台集成
- **JSON格式**: 标准OneNet JSON数据格式
- **自动封装**: 简化的API接口调用
- **回调机制**: 灵活的数据发送方式
- **错误处理**: 完善的错误状态管理

## API 接口

### 初始化函数
```c
OneNet_Status_t OneNet_Init(void);
void OneNet_SetSendCallback(void (*send_func)(const char *json_data));
uint32_t OneNet_GetNextMessageId(void);
```

### 基本数据类型
```c
OneNet_Status_t OneNet_SendBool(bool value, uint32_t message_id);
OneNet_Status_t OneNet_SendInt32(const char *identifier, int32_t value, uint32_t message_id);
OneNet_Status_t OneNet_SendFloat(const char *identifier, float value, uint32_t message_id);
OneNet_Status_t OneNet_SendString(const char *identifier, const char *value, uint32_t message_id);
OneNet_Status_t OneNet_SendEnum(const char *identifier, int value, uint32_t message_id);
```

### 复合数据类型
```c
OneNet_Status_t OneNet_SendArray(const char *identifier, const OneNet_Array_t *array, uint32_t message_id);
OneNet_Status_t OneNet_SendBitmap(const char *identifier, uint32_t bitmap, uint32_t message_id);
OneNet_Status_t OneNet_SendStruct(const char *identifier, const OneNet_Struct_t *struct_data, uint32_t message_id);
```

### 事件和服务
```c
OneNet_Status_t OneNet_SendErrorEvent(int error_code, uint32_t message_id);
OneNet_Status_t OneNet_SendServiceResponse(const char *service_id, bool result, uint32_t message_id);
```

### 多属性上报
```c
OneNet_Status_t OneNet_SendMultipleProperties(uint32_t message_id, const char *format, ...);
```

## 数据结构

### 状态枚举
```c
typedef enum {
    ONENET_STATUS_SUCCESS = 0,    // 成功
    ONENET_STATUS_ERROR = -1,     // 错误
    ONENET_STATUS_TIMEOUT = -2,   // 超时
    ONENET_STATUS_INVALID = -3    // 无效参数
} OneNet_Status_t;
```

### 消息类型
```c
typedef enum {
    ONENET_MSG_PROPERTY = 0,      // 属性上报
    ONENET_MSG_EVENT,             // 事件上报
    ONENET_MSG_SERVICE_RESPONSE   // 服务响应
} OneNet_MsgType_t;
```

### 数组结构
```c
typedef struct {
    int32_t *data;                // 数组数据指针
    uint8_t length;               // 数组长度
} OneNet_Array_t;
```

### 结构体类型
```c
typedef struct {
    int32_t params1;              // 参数1
    bool params2;                 // 参数2
} OneNet_Struct_t;
```

## 使用示例

### 基本初始化
```c
#include "onenet_data.h"
#include "4G.h"

// 发送回调函数
void onenet_send_callback(const char *json_data)
{
    // 通过4G模块发送到OneNet平台
    DTU_SendData(&dtu_handle, (uint8_t*)json_data, strlen(json_data));
    printf("发送到OneNet: %s\n", json_data);
}

int main(void)
{
    // 系统初始化
    SYSCFG_DL_init();
    
    // 初始化OneNet库
    if(OneNet_Init() == ONENET_STATUS_SUCCESS) {
        printf("OneNet库初始化成功\n");
    }
    
    // 设置发送回调函数
    OneNet_SetSendCallback(onenet_send_callback);
    
    while(1) {
        // 上报传感器数据
        OneNet_UploadSensorData();
        
        delay_cycles(160000000); // 5秒延时
    }
}
```

### 单个属性上报
```c
void OneNet_UploadTemperature(float temperature)
{
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendFloat(ONENET_PROP_TEMP, temperature, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("温度数据上报成功: %.1f°C\n", temperature);
    } else {
        printf("温度数据上报失败\n");
    }
}

void OneNet_UploadStatus(bool online_status)
{
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendBool(online_status, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("状态上报成功: %s\n", online_status ? "在线" : "离线");
    }
}
```

### 多属性组合上报
```c
void OneNet_UploadSensorData(void)
{
    // 读取传感器数据
    float temperature = 25.5f;
    int humidity = 60;
    bool device_status = true;
    int error_code = 0;
    
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    // 使用格式化字符串同时上报多个属性
    OneNet_Status_t result = OneNet_SendMultipleProperties(msg_id,
        "temp:%f,humidity:%d,status:%b,error:%d",
        ONENET_PROP_TEMP, temperature,
        ONENET_PROP_HUMIDITY, humidity,
        ONENET_PROP_STATUS, device_status,
        "error_code", error_code);
    
    if(result == ONENET_STATUS_SUCCESS) {
        printf("传感器数据上报成功\n");
    } else {
        printf("传感器数据上报失败\n");
    }
}
```

### 数组数据上报
```c
void OneNet_UploadArrayData(void)
{
    // 创建数组数据
    int32_t sensor_values[] = {100, 200, 150, 300, 250};
    OneNet_Array_t array_data = {
        .data = sensor_values,
        .length = sizeof(sensor_values) / sizeof(sensor_values[0])
    };
    
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendArray(ONENET_PROP_ARRAY, &array_data, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("数组数据上报成功\n");
    }
}
```

### 结构体数据上报
```c
void OneNet_UploadStructData(void)
{
    OneNet_Struct_t struct_data = {
        .params1 = 12345,
        .params2 = true
    };
    
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendStruct(ONENET_PROP_STRUCT, &struct_data, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("结构体数据上报成功\n");
    }
}
```

### 位图数据上报
```c
void OneNet_UploadBitmapData(void)
{
    // 位图表示各种状态标志
    uint32_t status_bitmap = 0;
    status_bitmap |= (1 << 0);  // 位0: 电源状态
    status_bitmap |= (1 << 2);  // 位2: 网络状态
    status_bitmap |= (1 << 5);  // 位5: 传感器状态
    
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendBitmap(ONENET_PROP_BITMAP, status_bitmap, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("位图状态上报成功: 0x%08X\n", status_bitmap);
    }
}
```

### 事件上报示例
```c
void OneNet_ReportError(int error_code)
{
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendErrorEvent(error_code, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("错误事件上报成功: 错误码 %d\n", error_code);
    }
}

void OneNet_ReportCriticalError(void)
{
    OneNet_ReportError(0x1001);  // 传感器故障
}

void OneNet_ReportNetworkError(void)
{
    OneNet_ReportError(0x2001);  // 网络连接失败
}
```

### 服务响应示例
```c
void OneNet_HandleServiceCall(const char *service_id, bool success)
{
    uint32_t msg_id = OneNet_GetNextMessageId();
    
    if(OneNet_SendServiceResponse(service_id, success, msg_id) == ONENET_STATUS_SUCCESS) {
        printf("服务响应发送成功: %s - %s\n", 
               service_id, success ? "成功" : "失败");
    }
}

// 处理远程控制命令
void OneNet_ProcessRemoteCommand(const char *command)
{
    bool result = false;
    
    if(strcmp(command, "reboot") == 0) {
        // 执行重启命令
        printf("执行设备重启\n");
        result = true;
    } else if(strcmp(command, "reset") == 0) {
        // 执行复位命令
        printf("执行设备复位\n");
        result = true;
    }
    
    // 响应命令执行结果
    OneNet_HandleServiceCall(ONENET_SERVICE_EXECUTE, result);
}
```

## JSON 数据格式

### 属性上报格式
```json
{
    "id": 123456,
    "version": "1.0",
    "params": {
        "temp": {
            "value": 25.5,
            "time": 1640995200000
        },
        "humidity": {
            "value": 60,
            "time": 1640995200000
        }
    }
}
```

### 事件上报格式
```json
{
    "id": 123457,
    "version": "1.0",
    "params": {
        "Error": {
            "value": {
                "ErrorCode": 1001
            },
            "time": 1640995200000
        }
    }
}
```

### 服务响应格式
```json
{
    "id": 123458,
    "code": 200,
    "data": {
        "result": true
    }
}
```

## 预定义标识符

### 属性标识符
```c
#define ONENET_PROP_ARRAY      "func_array"
#define ONENET_PROP_BITMAP     "func_bitmap"
#define ONENET_PROP_BOOL       "func_bool"
#define ONENET_PROP_ENUM       "func_enum"
#define ONENET_PROP_INT32      "func_int32"
#define ONENET_PROP_STRING     "func_string"
#define ONENET_PROP_STRUCT     "func_struct"

// 自定义属性
#define ONENET_PROP_TEMP       "temp"
#define ONENET_PROP_HUMIDITY   "humidity"
#define ONENET_PROP_PRESSURE   "pressure"
#define ONENET_PROP_GPS_LAT    "gps_lat"
#define ONENET_PROP_GPS_LON    "gps_lon"
#define ONENET_PROP_STATUS     "status"
```

### 事件和服务标识符
```c
#define ONENET_EVENT_ERROR     "Error"
#define ONENET_SERVICE_EXECUTE "execute"
```

## 配置说明

### OneNet平台配置
1. **产品创建**: 在OneNet控制台创建产品
2. **设备注册**: 添加设备并获取设备信息
3. **物模型定义**: 定义属性、事件、服务
4. **数据流创建**: 创建对应的数据流

### 设备端配置
```c
// 设备信息配置
#define ONENET_DEVICE_ID       "your_device_id"
#define ONENET_PRODUCT_ID      "your_product_id" 
#define ONENET_API_KEY         "your_api_key"
#define ONENET_DEVICE_KEY      "your_device_key"
```

## 注意事项

### 数据格式
1. **JSON规范**: 严格遵循OneNet平台JSON格式要求
2. **数据类型**: 确保数据类型与物模型定义一致
3. **时间戳**: 使用毫秒级Unix时间戳
4. **消息ID**: 确保消息ID的唯一性

### 网络传输
1. **数据大小**: 单次上报数据不超过平台限制
2. **频率限制**: 遵守平台的数据上报频率限制
3. **重试机制**: 在网络异常时实现重试逻辑
4. **缓存机制**: 离线时缓存数据，联网后补传

### 错误处理
1. **返回值检查**: 始终检查API函数返回值
2. **异常恢复**: 实现异常情况下的恢复机制
3. **日志记录**: 记录关键操作和错误信息
4. **状态监控**: 监控上报状态和网络状态

## 常见问题

**Q: 数据上报失败？**
A: 检查网络连接、JSON格式、设备认证信息

**Q: 平台收不到数据？**
A: 确认设备ID正确、物模型定义匹配、数据流已创建

**Q: 消息ID重复？**
A: 使用 `OneNet_GetNextMessageId()` 获取唯一ID

**Q: 数据格式错误？**
A: 检查JSON格式、数据类型、属性标识符

**Q: 上报频率过快？**
A: 遵守平台限制，适当增加上报间隔

## 扩展功能

### 批量数据上报
支持多个设备数据的批量上传，提高传输效率。

### 数据压缩
对大量数据进行压缩传输，节省流量成本。

### 离线缓存
网络断开时缓存数据，恢复后自动补传。

### 数据加密
对敏感数据进行加密传输，保障数据安全。

## 版本历史

- **v1.0**: 基本数据类型上报功能
- **v1.1**: 添加事件上报和服务响应
- **v1.2**: 完善错误处理和多属性上报功能 