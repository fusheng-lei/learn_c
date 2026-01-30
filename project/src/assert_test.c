/**
  ******************************************************************************
  * @file           : assert_test.c
  * @author         : frank
  * @brief          : 测试assert宏的使用。
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/29
  ******************************************************************************
  */
#include <assert.h>
#include <stdio.h>

void print_value(int* ptr) {
    // assert(ptr != NULL && "Pointer must not be NULL");
    assert(ptr != NULL); // Pointer must not be NULL
    printf("Value: %d\n", *ptr);
}

int main() {
    int x = 42;
    print_value(&x);  // 正常执行
    print_value(NULL); // 触发断言失败
    return 0;
}