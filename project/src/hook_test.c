/**
  ******************************************************************************
  * @file           : hook_test.c
  * @author         : frank
  * @brief          : 测试钩子函数的实现
  *                   通过函数指针实现不同函数的注册和调用
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/27
  ******************************************************************************
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义一个全局函数指针 g_pFun，用于指向不同的函数实现
int (*g_pFun)(int a, int b);

// 执行已注册的函数指针 g_pFun
void ExeFun(){
    int x = 1; // 定义第一个参数 x
    printf("This is ExeFun 1!\n");
    int y = 2; // 定义第二个参数 y
    int ret;   // 定义返回值 ret
    printf("This is ExeFun 2!\n");
    // 调用已注册的函数指针 g_pFun，并传入参数 x 和 y
    ret = g_pFun(x, y);
    // 打印函数调用的返回值
    printf("%d\n",ret);
}

// 注册函数指针，将传入的函数指针赋值给全局函数指针 g_pFun
//pFun是一个函数指针，指向 int (*)(int, int) 类型的函数
int RegFun(int (*pFun)(int a, int b)){
    g_pFun = pFun; // 将传入的函数指针 pFun 赋值给全局函数指针 g_pFun
    printf("This is RegFun!\n");
    return 0;
}

// 返回两个整数中的较大值
int max(int a, int b){
    printf("This is max!\n");
    if(a > b)
        return a;
    return b;
}

// 返回两个整数中的较小值
int min(int a, int b){
    printf("This is min!\n");
    if(a > b)
        return b;
    return a;
}

int main(int argc, char **argv){
    printf("&min = %p\n",&min);//以指针的形式打印地址，标准写法
    printf("&min = %0x\n",&min);//%0x是十六进制的格式化输出，输出32位，地址数据被截断了
    printf("&max = %p\n",&max);
    printf("&max = %0x\n",&max);
    printf("This is main 1!\n");
    // 注册 max 函数
    RegFun(max);
    printf("This is main 2!\n");
    // 执行已注册的函数
    ExeFun();
    printf("This is main 3!\n");
    // 注册 min 函数
    RegFun(min);
    printf("This is main 4!\n");
    // 执行已注册的函数
    ExeFun();
    printf("This is main 5!\n");

    return 0;
}