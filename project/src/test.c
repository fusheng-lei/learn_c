/**
  ******************************************************************************
  * @file           : test.c
  * @author         : Administrator
  * @brief          : None
  * @attention      : None
  * @date           : 2024/12/22
  ******************************************************************************
  */
#include <stdio.h>

int print_argc(int argc, char *argv[])
{
    // 打印程序名和参数个数
    printf("Program name: %s\n", argv[0]);
    printf("Number of arguments: %d\n", argc);

    // 遍历并打印所有参数
    for (int i = 1; i < argc; i++) {
        printf("Argument %d: %s\n", i, argv[i]);
    }

    return 0;
}

int test_point(int argc, char *argv[])
{
    char ac[] = {0,1,2,3,4,5,6,7,8,9,};
    char *p = ac;
    char *p1 = &ac[5];
    printf("p   = %p\n", p);//%p是指针的格式化输出
    printf("p+1 = %p\n", p+1);
    printf("*(p+1) = %d\n", *(p+1));
    //*(p+n) <--> p[n]
    printf("p1-p = %d\n", p1-p);//得到是两个指针之间的元素个数

    int ai[] = {0,1,2,3,4,5,6,7,8,9,};
    int *q = ai;
    int *q1 = &ai[5];
    printf("q   = %p\n", q);
    printf("q+1 = %p\n", q+1);
    printf("*(q+1) = %d\n", *(q+1));
    printf("*q+5 = %d\n", *q+5);
    printf("q1-q = %d\n", q1-q);

    char *str = "Hello, world!";
    printf("str = %s\n", str);
    printf("str = %p\n", str);
    printf("*str= %c\n", *str);
    printf("str+1 = %p\n", str+1);

    int x = 5;
    int *p2 = &x;
    printf("p2 = %p\n", p2);
    printf("p2 = %d\n", p2);
    printf("*p2 = %d\n", *p2);

    return 0;
}