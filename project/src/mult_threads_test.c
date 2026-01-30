/**
  ******************************************************************************
  * @file           : mult_threads_test.c
  * @author         : frank
  * @brief          : 模拟多线程环境下的共享资源访问
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/08/02
  ******************************************************************************
  */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 共享计数器
int counter = 0;
// 定义互斥锁
pthread_mutex_t mutex;

// 被多线程调用的函数
void* increment_counter(void* arg) {
    int thread_id = *(int*)arg;
    int i;
    for (int i = 0; i < 5; i++) {
        // 加锁
        pthread_mutex_lock(&mutex);

        // 读取当前计数器值
        int current_value = counter;

        // 模拟一些处理时间
        usleep(1000);  // 1毫秒

        // 增加计数器
        counter = current_value + 1;

        printf("线程 %d: 读取值=%d, 写入值=%d\n", thread_id, current_value, counter);

        // 解锁
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_ids[3] = {1, 2, 3};

    // 初始化互斥锁
    pthread_mutex_init(&mutex, NULL);

    printf("%s %s line %d\n TIME:%s  %s\n", __FILE__, __FUNCTION__, __LINE__, __DATE__, __TIME__);
    // 创建3个线程
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, increment_counter, &thread_ids[i]);
    }

    // 等待所有线程完成
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // 销毁互斥锁
    pthread_mutex_destroy(&mutex);

    // 打印最终结果
    printf("\n最终计数器值: %d (期望值: 15)\n", counter);

    return 0;
}