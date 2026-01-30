/**
  ******************************************************************************
  * @file           : union_test.c
  * @author         : Administrator_frank
  * @brief          : 使用联合（Union）类型，联合类型的所有成员共享同一块内存，也称为变体记录（Variant Record）
  * @attention      : None
  * @date           : 2025/1/5
  ******************************************************************************
  */
#include <stdio.h>
#include <string.h>

// 定义一个变体记录结构体
struct DataPacket {
    int type; // 用于指示当前数据类型
    union {
        int intValue;
        float floatValue;
        char strValue[20];
    } data;
};

// 定义一个联合类型
union Data {
    int intValue;
    float floatValue;
    char strValue[20];
};

int main() {
    // 创建一个联合变量
    union Data data;

    // 使用整数类型
    data.intValue = 10;
    printf("Integer Value: %d\n", data.intValue);

    // 使用浮点数类型
    data.floatValue = 3.14;
    printf("Float Value: %.2f\n", data.floatValue);

    // 使用字符串类型
    snprintf(data.strValue, sizeof(data.strValue), "Hello, World!");
    printf("String Value: %s\n", data.strValue);

    struct DataPacket packet;

    // 设置为整数类型
    packet.type = 1;
    packet.data.intValue = 10;
    printf("Type: %d, Value: %d\n", packet.type, packet.data.intValue);

    // 设置为浮点数类型
    packet.type = 2;
    packet.data.floatValue = 3.14;
    printf("Type: %d, Value: %.2f\n", packet.type, packet.data.floatValue);

    // 设置为字符串类型
    packet.type = 3;
    strcpy(packet.data.strValue, "Hello, World!");
    printf("Type: %d, Value: %s\n", packet.type, packet.data.strValue);

    return 0;
}