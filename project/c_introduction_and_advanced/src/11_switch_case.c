/*** 
 * @Author       : frank
 * @Date         : 2025-06-19 23:00:40
 * @Version      : V1.0.0
 * @LastEditTime : 2025-11-09 09:05:27
 * @LastEditors  : frank
 * @FilePath     : \c_prj\c_Introduction_and_Advanced\src\11_switch_case.c
 * @Description  : TODO 描述该文件的功能
 */
#include <stdio.h>

int main(int argc, char *argv[])
{
    int grade = 0;
    printf("Please input your grade: ");
    scanf("%d",&grade);

    grade = grade / 10;

    switch(grade)
    {
        case 10:
        case 9:
            printf("A\n");
            break;
        case 8:
            printf("B\n");
            break;
        case 7:
            printf("C\n");
            break;
        case 6:
            printf("D\n");
            break;
        default:
            printf("E\n");
            break;
    }
    

    return 0;
}
