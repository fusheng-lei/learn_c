/*
 * @Author: fusheng 79458297@qq.com
 * @Date: 2025-06-19 23:00:40
 * @LastEditors: fusheng 79458297@qq.com
 * @LastEditTime: 2025-11-09 08:59:02
 * @FilePath: \c_prj\c_Introduction_and_Advanced\src\2_scanf.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <stdio.h>

// int main(int argc, char *argv[])
// {
//     int a;
//     int b;

//     printf("请输入两个数字，格式a b\n");
//     //scanf("%d %d", &a, &b);
//     scanf("price%d %d", &a, &b);

//     printf("a = %d, b = %d\n", a, b);

//     return 0;
// }

int main()
{
    const int AMOUNT = 100;
    int price = 0;

    printf("请输入金额（元）:\n");
    scanf("%d", &price);
    // scanf("price%d %d", &a, &b);

    int change = AMOUNT - price;
    printf("找您%d元。\n", change);

    return 0;
}
