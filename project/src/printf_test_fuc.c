/**
  ******************************************************************************
  * @file           : printf_test_fuc.c
  * @author         : frank
  * @brief          : 重新定义printf，使其每次都自动打印函数名、行号
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/11/11
  ******************************************************************************
  */
#include <stdio.h>

// 定义带文件名、函数名和行号的printf
// #define PRINTF(...) printf("[%s:%d] %s(): ", __FILE__, __LINE__, __func__), printf(__VA_ARGS__)

#define PRINTF(format, ...) printf("[%s:%d] %s(): " format, __FILE__, __LINE__, __func__, ##__VA_ARGS__)

void test_function() {
    PRINTF("这是一条调试信息\n");
    PRINTF("变量值: %d\n", 42);
    PRINTF("字符串: %s\n", "Hello World");
}

int main() {
    PRINTF("程序开始\n");
    test_function();
    PRINTF("程序结束\n");
    printf("this is the end ""of main func\n");
    return 0;
}