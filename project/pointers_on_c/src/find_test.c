/**
******************************************************************************
  * @file           : argc_test.c
  * @author         : Administrator_frank
  * @brief          : 查找目录中的文件，并写入信息。
  * @attention      : None
  * @date           : 2025/1/7
  ******************************************************************************
  */

#include <stdio.h>
#include <windows.h>

int main() {
    WIN32_FIND_DATA findFileData;
    HANDLE hFind;
    char path[] = "E:\\Code\\c_prj\\DEV_C\\Project\\Pointers_on_c\\src\\*.txt"; // 目标目录和文件类型

    // 查找第一个.txt文件
    hFind = FindFirstFile(path, &findFileData);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("未找到.txt文件\n");
        return 1;
    }
    do {
        // 打印找到的文件名
        printf("找到文件: %s\n", findFileData.cFileName);

        // 构造完整路径
        char fullFilePath[MAX_PATH];
        snprintf(fullFilePath, MAX_PATH, "E:\\Code\\c_prj\\DEV_C\\Project\\Pointers_on_c\\src\\%s", findFileData.cFileName);

        // 以追加方式打开文件，写入信息
        FILE *fp = fopen(fullFilePath, "a");
        if (fp) {
            fprintf(fp, "\n写入的信息: 这是自动添加的一行。\n");
            fclose(fp);
        } else {
            printf("无法打开文件: %s\n", fullFilePath);
        }
    } while (FindNextFile(hFind, &findFileData) != 0);

    FindClose(hFind);
    return 0;
}
