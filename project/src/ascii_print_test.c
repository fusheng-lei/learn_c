/**
  ******************************************************************************
  * @file           : ascii_print_test.c
  * @author         : frank
  * @brief          : 打印ascii码
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */

#include <stdio.h>
#include <ctype.h>

void hexdump(const unsigned char *buf, size_t length) {
    for (size_t i = 0; i < length; i += 16) {
        // 先打印十六进制部分
        printf("%08zx: ", i);
        for (size_t j = 0; j < 16; j++) {
            if (i + j < length) {
                printf("%02x ", buf[i + j]);
            } else {
                printf("   ");  // 对齐空格
            }
        }

        // 然后打印ASCII部分（就是你问的代码）
        printf(" ");
        for (size_t j = 0; j < 16; j++) {
            if (i + j < length) {
                unsigned char ch = buf[i + j];
                putchar(isprint(ch) ? ch : '.');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

int main() {
    unsigned char buf[] = {0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x00, 0x57, 0x6F, 0x72, 0x6C, 0x64};
    // 对应ASCII: 'H' 'e' 'l' 'l' 'o' '\0' 'W' 'o' 'r' 'l' 'd'
    hexdump(&buf[0],sizeof(buf));
    putchar(0x64);
    return 0;
}