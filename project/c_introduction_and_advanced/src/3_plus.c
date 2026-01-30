/*
 * @author       : frank
 * @date         : Do not edit
 * @version      : V1.0.0
 * @lastEditTime : Do not edit
 * @lastEditors  : frank
 * @filePath     : Do not edit
 * @description  : TODO 描述该文件的功能
 */
#include <stdio.h>

int main() 
{
    int a,b;
    printf("请输入两个整数(格式a b):");
    scanf("%d %d",&a,&b);
    double c = (a+b) /2.0;
    printf("%d和%d的均值=%f\n",a,b,c);
    return 0;
}
