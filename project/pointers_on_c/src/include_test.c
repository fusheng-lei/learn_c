/**
  ******************************************************************************
  * @file           : include_test.c
  * @author         : Administrator_frank
  * @brief          : 宏定义测试
  * @attention      : None
  * @date           : 2025/1/8
  ******************************************************************************
  */
#include <stdio.h>

#define SQUARE_1(x) x * x
#define SQUARE_2(x) (x) * (x)
#define SQUARE_3(x) ((x) * (x))
#define DOUBLE(x) (x) + (x)
#define PRINT(FORMAT, VALUE) \
    printf("The value is " FORMAT "\n", VALUE)
#define PRINT_2(FORMAT, VALUE) \
    printf("The value of " #VALUE\
    " is " FORMAT"\n", VALUE)   //#VALUE将VALUE转换为字符串字面量
/*
*#FORMAT 是预处理器操作符 # 的结果，它将宏 FORMAT 的值转换为字符串字面量。
例如，如果 FORMAT 被定义为 "%d"，那么 #FORMAT 将会被替换为字符串 "\"%d\""。
这种方式会导致格式字符串中包含额外的引号，因此 printf 会将 FORMAT 作为一个普通的字符串输出，而不是作为格式说明符。
例如，输出可能会是 The value is "%d"，而不是格式化后的值.
*/
#define ADD_TO_SUM(sum_number, value) \
    sum ## sum_number += value  //##是预处理器操作符，它将两个符号连接在一起，形成一个新的符号
int main() {

    printf("This code is in file: %s\n", __FILE__);
    printf("This code is compiled on: %s\n", __DATE__);
    printf("This code is compiled at: %s\n", __TIME__);
    printf("This code is compiled in function: %s\n", __func__);
    printf("This code is compiled in line: %d\n", __LINE__);

    const int a = 5;
    printf("SQUARE_1(x) = %d\n", SQUARE_1(a+1));
    printf("SQUARE_2(x) = %d\n", SQUARE_2(a+1));
    printf("SQUARE_3(x) = %d\n", SQUARE_3(a+1));
    printf("DOUBLE(x) = %d\n", DOUBLE(a+1));
    printf("10*DOUBLE(x) = %d\n", 10*DOUBLE(a+1));

    int sum5 = 10;
    PRINT("%d",a+3);
    PRINT_2("%d",a+3);
    printf("ADD_TO_SUM = %d\n", ADD_TO_SUM(5, 10));
    return 0;
}