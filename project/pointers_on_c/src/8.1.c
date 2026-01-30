/*** 
 * @Author       : frank
 * @Date         : 2025-06-19 23:00:40
 * @Version      : V1.0.0
 * @LastEditTime : 2025-11-09 11:34:30
 * @LastEditors  : frank
 * @FilePath     : \src\8.1.c
 * @Description  : TODO 描述该文件的功能
 */

#include <stdio.h>

void func(void)
{
    printf("This is a function.\n");
}

int main(int argc, char *argv[])
{
    int a [10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int *c;
    c = &a[0];
    printf("c = %p\n", c);
    printf("*c = %d\n", *c);
    printf("a = %p\n", a);
    printf("a[0] = %d\n", a[0]);

    printf("Hello, world!\n");

    return 0;
}
