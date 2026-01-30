/**
  ******************************************************************************
  * @file           : struct_size_test.c
  * @author         : frank
  * @brief          : 测试结构体大小及内存布局
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/08/18
  ******************************************************************************
  */
#include <stdio.h>

typedef struct {
    unsigned int num;
    unsigned int chip;
    unsigned char ch;
    unsigned char rx;
    unsigned char tx;
} MyStruct;

void print_struct(void *p) {
    MyStruct *my_struct = (MyStruct *)p;

    printf("num = 0x%0x\n", my_struct->num);
    printf("chip = 0x%0x\n", my_struct->chip);
    printf("ch = 0x%0x\n", my_struct->ch);
    printf("rx = 0x%0x\n", my_struct->rx);
    printf("tx = 0x%0x\n", my_struct->tx);

    printf("Size of MyStruct: %zu bytes\n", sizeof(MyStruct));
    printf("Size of int: %zu bytes\n", sizeof(int));
    printf("Size of char: %zu bytes\n", sizeof(char));
    return 0;
}

void print_data (void *p) {
    int i;
    MyStruct *my_struct = (MyStruct *)p;

    for (i = 0; i < sizeof(MyStruct); i++) {
        printf("Data at offset %d: %02x\n", i, *((unsigned char *)my_struct + i));
    }

    return 0;
}

int main() {
    MyStruct s;
    s.num = 12345;
    s.chip = 67890;
    s.ch = 65;
    s.rx = 1;
    s.tx = 8;

    print_struct((void *)&s);

    print_data((void *)&s);

    return 0;
}