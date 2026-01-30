/**
  ******************************************************************************
  * @file           : printf_test.c
  * @author         : frank
  * @brief          : 测试printf打印效果
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */

#include <stdio.h>

int main() {
    int a = 123;
    float b = 3.14159;
    char c = 'A';
    char str[] = "Hello";

    // 整数输出
    printf("整数: %d\n", a);        // 十进制
    printf("八进制: %o\n", a);      // 八进制
    printf("十六进制: %x\n", a);    // 十六进制小写
    printf("十六进制: %X\n", a);    // 十六进制大写

    // 浮点数输出
    printf("浮点数: %f\n", b);      // 默认6位小数
    printf("科学计数法: %e\n", b);  // 小写e
    printf("科学计数法: %E\n", b);  // 大写E

    // 字符和字符串
    printf("字符: %c\n", c);
    printf("字符串: %s\n", str);



        int num = 123;
        float pi = 3.1415926;

        // 宽度控制
        printf("|%5d|\n", num);     // 右对齐，宽度5
        printf("|%-5d|\n", num);    // 左对齐，宽度5
        printf("|%05d|\n", num);    // 前导0，宽度5

        // 浮点数精度控制
        printf("|%8.2f|\n", pi);    // 总宽度8，2位小数
        printf("|%.3f|\n", pi);     // 3位小数，自动宽度
        printf("|%10.4f|\n", pi);   // 总宽度10，4位小数

        // 字符串宽度控制
        char name[] = "Tom";
        printf("|%10s|\n", name);   // 右对齐，宽度10
        printf("|%-10s|\n", name);  // 左对齐，宽度10
        printf("|%.2s|\n", name);   // 只输出前2个字符



        int positive = 123;
        int negative = -123;

        // 显示正负号
        printf("带符号: %+d\n", positive);
        printf("带符号: %+d\n", negative);

        // 空格标志
        printf("空格: % d\n", positive);
        printf("空格: % d\n", negative);

        // 对齐和填充
        printf("左对齐: |%-10d|\n", positive);
        printf("前导0: |%010d|\n", positive);

        // 十六进制前缀
        printf("带前缀: %#x\n", positive);
        printf("带前缀: %#X\n", positive);

        // 输出%符号本身
        printf("折扣: 20%%\n");

        // 指针输出
        int x = 100;
        printf("变量地址: %p\n", &x);

        // 字符计数
        int count;
        printf("Hello World%n\n", &count);
        printf("前面输出了 %d 个字符\n", count);

        // 打印表头
        printf("┌──────────┬──────────┬──────────┐\n");
        printf("│ %-8s │ %-8s │ %-8s │\n", "姓名", "年龄", "成绩");
        printf("├──────────┼──────────┼──────────┤\n");

        // 打印数据行
        printf("│ %-8s │ %8d │ %8.1f │\n", "张三", 20, 85.5);
        printf("│ %-8s │ %8d │ %8.1f │\n", "李四", 22, 92.0);
        printf("│ %-8s │ %8d │ %8.1f │\n", "王五", 19, 78.5);

        printf("└──────────┴──────────┴──────────┘\n");

        struct Student {
            char name[20];
            int age;
            float score;
        };

        struct Student students[3] = {
            {"Alice", 20, 88.5},
            {"Bob", 22, 76.0},
            {"Charlie", 19, 95.5}
        };

        // 打印学生信息表格
        printf("\n");
        printf("╔══════════════════════════════╗\n");
        printf("║         学生信息表           ║\n");
        printf("╠════════════╦══════╦══════════╣\n");
        printf("║ %-10s ║ %4s ║ %8s ║\n", "姓名", "年龄", "成绩");
        printf("╠════════════╬══════╬══════════╣\n");

        for(int i = 0; i < 3; i++) {
            printf("║ %-10s ║ %4d ║ %8.1f ║\n",
                   students[i].name,
                   students[i].age,
                   students[i].score);
        }

        printf("╚════════════╩══════╩══════════╝\n");

        int width = 10;
        int precision = 3;
        float number = 3.1415926;

        // 使用*号动态指定宽度和精度
        printf("|%*.*f|\n", width, precision, number);

        // 分别指定宽度和精度
        printf("|%*d|\n", width, 123);
        printf("|%.*f|\n", precision, number);

    return 0;
}