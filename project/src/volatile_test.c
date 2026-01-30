/**
  ******************************************************************************
  * @file           : volatile_test.c
  * @author         : frank
  * @brief          : 测试volatile关键字的使用。
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/27
  ******************************************************************************
  */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

volatile int flag = 1;

void *fun_thread(void *p) {
  sleep(2);
  flag = 0;
  return NULL;
}

int main() {
  pthread_t t1;
  if (pthread_create(&t1, NULL, fun_thread, NULL) != 0) {
    perror("pthread_create");
    return 1;
  }
  while (flag == 1);

  pthread_join(t1, NULL);
  printf("flag = %d\n", flag);
  return 0;
}