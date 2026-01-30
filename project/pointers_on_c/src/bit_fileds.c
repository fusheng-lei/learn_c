/**
  ******************************************************************************
  * @file           : bit_fileds.c
  * @author         : Administrator_frank
  * @brief          : 位段是一种数据结构，用于将数据压缩到一个字节中
  * @attention      : None
  * @date           : 2025/1/5
  ******************************************************************************
  */
#include <stdio.h>

// 定义一个包含位段的结构体
struct DeviceStatus {
    unsigned int isPowerOn : 1;   // 1位
    unsigned int isBatteryLow : 1; // 1位
    unsigned int temperature : 4;  // 4位
    unsigned int errorCode : 8;    // 8位
};

int main() {
    struct DeviceStatus status;

    // 设置位段的值
    status.isPowerOn = 1;
    status.isBatteryLow = 0;
    status.temperature = 10; // 假设温度范围是0-15
    status.errorCode = 0x5A; // 假设错误代码是8位的

    // 打印位段的值
    printf("Power On: %s\n", status.isPowerOn ? "Yes" : "No");
    printf("Battery Low: %s\n", status.isBatteryLow ? "Yes" : "No");
    printf("Temperature: %d\n", status.temperature);
    printf("Error Code: 0x%02X\n", status.errorCode);

    return 0;
}