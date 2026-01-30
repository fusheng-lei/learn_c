/**
  ******************************************************************************
  * @file           : str_test.c
  * @author         : Administrator_frank
  * @brief          : 字符串测试
  * @attention      : None
  * @date           : 2025/1/1
  ******************************************************************************
  */
#include <stdio.h>
#include <string.h>

/*
** 从一个字符数组中提取空白字符分隔的标记并把它们打印出来（每行一个）。
*/
void print_tokens( char *line )
{
    static char whitespace[] = " \t\f\r\v\n";
    char  *token;

    for( token = strtok( line, whitespace );
        token != NULL;
        token = strtok( NULL, whitespace ) )
        printf( "Next token is %s\n", token );
}

int main( void )
{
    char string[40] = "Hello,world! happy New Year!";
    char buffer[] = "25,142,330,Simth,J,239-4123";
    char *ans;
    int len1,len2;

    ans = strchr(string, 'w');
    printf("ans = %s\n", ans);

    ans = strpbrk(string,"aeiou");
    printf("ans = %s\n", ans);

    len1 = strspn(buffer,"0123456789");
    len2 = strspn(buffer,",0123456789");

    printf("len1 = %d\n", len1);
    printf("len2 = %d\n", len2);

    print_tokens( string );

    printf("the end of main!\n");

    return 0;
}