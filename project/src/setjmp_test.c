/**
  ******************************************************************************
  * @file           : setjmp_test.c
  * @author         : frank
  * @brief          : 测试 setjmp 和 longjmp 的使用
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/08/22
  ******************************************************************************
  */

#include <setjmp.h>
#include <stdio.h>
jmp_buf buf;

void banana()
{
    printf("in banana() \n");
    longjmp(buf, 1);
    /*以下代码不执行*/
    printf("you’ll never see this, because i longjmp’d");
}
int main()
{
    if(setjmp(buf))
        printf("back in main\n");
    else
    {
        printf("first time through\n");
        banana();
    }
}