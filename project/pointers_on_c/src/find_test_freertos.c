/**
  ******************************************************************************
  * @file           : find_test_freertos.c
  * @author         : frank
  * @brief          : 修改为适应freertos的查找文件功能。
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/07/22
  ******************************************************************************
  */

#include <stdio.h>
#include <windows.h>
#include "FreeRTOS.h"
#include "task.h"

void vFindTxtFilesTask(void *pvParameters) {
    WIN32_FIND_DATA findFileData;
    HANDLE hFind;
    char path[] = "E:\\Code\\c_prj\\DEV_C\\Project\\Pointers_on_c\\src\\*.txt";

    hFind = FindFirstFile(path, &findFileData);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("未找到.txt文件\n");
        vTaskDelete(NULL);
    }
    do {
        printf("找到文件: %s\n", findFileData.cFileName);
        char fullFilePath[MAX_PATH];
        snprintf(fullFilePath, MAX_PATH, "E:\\Code\\c_prj\\DEV_C\\Project\\Pointers_on_c\\src\\%s", findFileData.cFileName);
        FILE *fp = fopen(fullFilePath, "a");
        if (fp) {
            fprintf(fp, "\n写入的信息: 这是自动添加的一行。\n");
            fclose(fp);
        } else {
            printf("无法打开文件: %s\n", fullFilePath);
        }
    } while (FindNextFile(hFind, &findFileData) != 0);
    FindClose(hFind);
    vTaskDelete(NULL);
}

int main() {
    xTaskCreate(vFindTxtFilesTask, "FindTxtFiles", 2048, NULL, 1, NULL);
    vTaskStartScheduler();
    while(1) {
        // 主循环
    }
    return 0;
}
