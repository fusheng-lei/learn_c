/**
  ******************************************************************************
  * @file           : record_data.c
  * @author         : frank
  * @brief          : 记录特定包数的数据
  * @version        : 1.0
  * @attention      : None
  * @date           : 2026/01/29
  ******************************************************************************
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

char g_buffer[50] = {0};

int main(void)
{
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    unsigned char buffer[10] = {1,2,3,4,5,6,7,8,9,10};
    const size_t BUFFER_LEN = sizeof buffer;
    const size_t GBUFFER_LEN = sizeof g_buffer;

    for (i = 0; i < 10; i++)
    {
        if (i < 5)
        {
            if (j + BUFFER_LEN <= GBUFFER_LEN)
            {
                memcpy(g_buffer + j, buffer, BUFFER_LEN);
                j += BUFFER_LEN;
            }
            else
            {
                fprintf(stderr, "g_buffer overflow prevented\n");
                break;
            }
        }
    }

    printf("buffer: ");
    for (k = 0; k < BUFFER_LEN; k++)
    {
        printf("%u ", (unsigned)buffer[k]);
    }
    printf("\n");

    printf("g_buffer (bytes %zu): ", j);
    for (k = 0; k < j; k++)
    {
        printf("%u ", (unsigned)(unsigned char)g_buffer[k]);
    }
    printf("\n");

    return 0;
}