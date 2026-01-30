/**
  ******************************************************************************
  * @file           : sscanf_test.c
  * @author         : frank
  * @brief          : 测试sscanf函数
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/23
  ******************************************************************************
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#define open  _open
#define read  _read
#define close _close
#else
#include <unistd.h>
#include <fcntl.h>
#endif

int main(int argc, char *argv[])
{
    const char *path = "data.txt"; // 默认要打开的文本文件（可通过 argv 修改）
    if (argc >= 2) path = argv[1];

    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    enum { BUF_SIZE = 4096 };
    char buf[BUF_SIZE + 1];
    ssize_t n = read(fd, buf, BUF_SIZE);
    if (n < 0) {
        perror("read");
        close(fd);
        return 2;
    }
    close(fd);

    buf[n] = '\0'; // 确保以 '\0' 结束，便于 sscanf 使用

    /* 示例：假设文件首行内容格式为 "Name Age Height"
        例如：JohnDoe 28 1.75
        sscanf 用法演示：解析为字符串、整数、浮点数
    */
    char name[64];
    int age = 0;
    float height = 0.0f;

    int matched = sscanf(buf, "%63s %d %f", name, &age, &height);
    if (matched == 3) {
        printf("解析成功:\n");
        printf(" name  = %s\n", name);
        printf(" age   = %d\n", age);
        printf(" height= %.2f\n", height);
    } else {
        printf("解析失败，matched = %d\n", matched);
        printf("读取的内容(前512字节):\n%.512s\n", buf);
    }

    return 0;
}