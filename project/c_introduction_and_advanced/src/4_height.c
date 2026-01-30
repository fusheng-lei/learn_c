/*** 
 * @Author       : frank
 * @Date         : 2025-06-19 23:00:40
 * @Version      : V1.0.0
 * @LastEditTime : 2025-11-09 09:06:21
 * @LastEditors  : frank
 * @FilePath     : \c_prj\c_Introduction_and_Advanced\src\4_height.c
 * @Description  : TODO 描述该文件的功能
 */

#include <stdio.h>

int main()
{
    printf("请输入您的身高(英尺 英寸):\n");
    double foot;
    double inch;

    scanf("%lf %lf", &foot, &inch);

    printf("您的身高是%f米。\n", ((foot + inch / 12) * 0.3048));

    return 0;
}
