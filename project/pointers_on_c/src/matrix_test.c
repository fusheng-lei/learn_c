/**
  ******************************************************************************
  * @file           : matrix_test.c
  * @author         : Administrator
  * @brief          : 二维数组的指针引用和访问
  * @attention      : int *p = matrix[0]; int (*q)[3] = matrix;
  * @date           : 2024/12/28
  ******************************************************************************
  */
#include <stdio.h>

int main(int argc, char *argv[])
{
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int *p = matrix[0]; // 声明指向整型的指针p，指向matrix[0]的首地址
    int (*q)[3] = matrix;// 声明指向整型数组的指针q，指向matrix的第一行
    int i;
    int j;

    for (i = 0; i < 9; i++)
    {
        printf("%d ", *(p + i));
    }
    printf("\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%d ", *(*(q + i) + j));
        }
        printf("\n");

        // printf("%d ", *(*q + i));
    }

    printf("*p = %d\n", *p);
    printf("*(p + 1) = %d\n", *(p + 1));
    printf("*(*(matrix + 1) + 1) = %d\n", *(*(matrix + 1) + 1));
    printf("*(q + 1) = %p\n", *(q + 1));
    printf("*(*(q + 1)) = %d\n", *(*(q + 1)));
    printf("*((*q + 1 )+ 1) = %d\n", *(*(q + 1) + 1));

    printf("the end of main!\n");
    return 0;
}