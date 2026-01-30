/**
  ******************************************************************************
  * @file           : array_of_pointers.c
  * @author         : Administrator_frank
  * @brief          : 指针数组
  * @attention      : None
  * @date           : 2024/12/28
  ******************************************************************************
  */
#include <stdio.h>

int main() {
    // 指向整数的指针数组
    int a = 10, b = 20, c = 30;
    int *arr[] = {&a, &b, &c}; // 指针数组，包含三个指针，分别指向a、b、c

    char *say[]={"hey","welcome","language"};//指针数组，包含三个指针，分别指向字符串
    char **p=say;// 指向指针数组的指针

    // 打印指针数组中每个指针所指向的值
    for (int i = 0; i < 3; i++) {
        printf("%d ", *arr[i]);
    }

    printf("\n");
    printf("arr[0] = %p\n", arr[0]);
    printf("*arr[0] = %d\n", *arr[0]);
    printf("arr[1] = %p\n", arr[1]);
    printf("arr[2] = %p\n", arr[2]);
    printf("p = %p\n", p);
    printf("*p(%%p) = %p\n", *p);
    printf("*p(%%s) = %s\n", *p);
    printf("**p(%%s) = %c\n", **p);
    printf("*say=%s\n",*say);//say[0]
    printf("*say+1=%s\n",*say+1);//say[0]的地址+1
    printf("*say[2]=%c\n",*say[2]);//*say[2]等价于*(say[2]),say[2]等价于*(say+2)
    printf("*(say+1)=%s\n",*(say+1));//say[1]

    return 0;
}