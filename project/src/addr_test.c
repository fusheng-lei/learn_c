/**
  ******************************************************************************
  * @file           : addr_test.c
  * @author         : frank
  * @brief          : 以不同的数据类型访问同一内存地址的测试
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/27
  ******************************************************************************
  */
#include <stdio.h>

// 定义一个全局的字符数组
char global_data[600];

// 定义一个函数，返回指向全局数据的指针
char* get_data_address() {
    return global_data; // 返回全局数组的地址
}

// 模拟数据更新的函数
void update_data() {
    for (int i = 0; i < 600; i++) {
        global_data[i] = i % 256; // 用0到255的值填充数组
    }
}

int main() {
    // 更新数据
    update_data();

    // 获取数据地址
    char* data_ptr = get_data_address();
    short int* data_short_ptr = get_data_address();
    // 打印数据
    for (int i = 0; i < 600; i++) {
        if(i < 10)
            printf("%02X ", data_ptr[i]); // 打印每个字节的十六进制值
    }
    printf("\n");

    // 打印数据
    for (int i = 0; i < 600; i++) {
        if(i < 10)
            printf("%02X ", data_short_ptr[i]); // 打印每个字节的十六进制值
    }
    printf("\n");
    // 可以再次更新数据并打印，以验证数据的实时更新
    update_data();
    printf("After updating again:\n");
    for (int i = 0; i < 600; i++) {
        if(i < 10)
            printf("%02X ", data_ptr[i]);
    }
    printf("\n");

    return 0;
}