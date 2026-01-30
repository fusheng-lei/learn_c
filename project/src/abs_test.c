/**
  ******************************************************************************
  * @file           : abs_test.c
  * @author         : frank
  * @brief          : TODO 描述该文件的功能
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/30
  ******************************************************************************
  */
#include <stdio.h>
#include <stdlib.h>

unsigned int abs_test(unsigned int x)
{
  double freq;
  unsigned int ret;
  freq = (x + 66.0)/25 + 80;

  printf("%f\n", freq);
  ret = (unsigned int)freq;
  printf("%u\n", freq);

  ret = abs(freq);
  printf("%d\n", freq);

  freq = abs(freq * 100);

  printf("%f\n", freq);
  return freq;
}

int main()
{
  unsigned int freq;
  freq = abs_test(66);

  printf("%d\n", freq);

}