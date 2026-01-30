/**
  ******************************************************************************
  * @file           : cache_test.c
  * @author         : frank
  * @brief          : TODO 描述该文件的功能
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/08/24
  ******************************************************************************
  */

#include <string.h>

#define DUMBCOPY for(i = 0; i < 65536; i++) \
    destination[i] = source[i]
#define SMARTCOPY memcpy(destination, source, 65536)

int main(void)
{
    char source[65536], destination[65536];
    int i, j;
    for(j = 0; j < 100; j++)
        SMARTCOPY;

    return 0;
}
