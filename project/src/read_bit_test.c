/**
  ******************************************************************************
  * @file           : read_bit_test.c
  * @author         : frank
  * @brief          : 读bit头文件信息
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define BITSTREAM_HEADER_SIZE 256  // 典型的bit文件头部大小

// 从bit文件中查找并提取日期时间信息
int extract_build_time(const char* filename, char* date_time, size_t buf_size) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("无法打开文件: %s\n", filename);
        return -1;
    }

    // 读取文件头部
    uint8_t header[BITSTREAM_HEADER_SIZE];
    size_t bytes_read = fread(header, 1, BITSTREAM_HEADER_SIZE, file);
    fclose(file);

    if (bytes_read < BITSTREAM_HEADER_SIZE) {
        printf("文件太小或读取错误\n");
        return -1;
    }

    // 在头部中查找日期时间模式
    // Vivado通常在头部包含类似 "Built on: " 或 "Date: " 的字符串
    const char* patterns[] = {
        "Built on:",
        "Date:",
        "built on",
        "Built",
        // 可以添加更多可能的模式
    };

    int found = 0;

    for (int i = 0; i < sizeof(patterns) / sizeof(patterns[0]); i++) {
        const char* pattern = patterns[i];
        size_t pattern_len = strlen(pattern);

        for (size_t j = 0; j < BITSTREAM_HEADER_SIZE - pattern_len - 50; j++) {
            if (memcmp(&header[j], pattern, pattern_len) == 0) {
                // 找到模式，提取后面的日期时间信息
                size_t start = j + pattern_len;
                size_t end = start;

                // 找到行尾或缓冲区结束
                while (end < BITSTREAM_HEADER_SIZE && header[end] != '\n' && header[end] != '\r') {
                    end++;
                }

                size_t info_len = end - start;
                if (info_len > 0 && info_len < buf_size - 1) {
                    // 跳过前导空格
                    while (start < end && (header[start] == ' ' || header[start] == '\t')) {
                        start++;
                        info_len--;
                    }

                    if (info_len > 0) {
                        memcpy(date_time, &header[start], info_len);
                        date_time[info_len] = '\0';
                        found = 1;
                        break;
                    }
                }
            }
        }

        if (found) break;
    }

    if (!found) {
        // 如果没有找到标准格式，尝试直接搜索常见的时间格式
        // 搜索类似 "2024" 这样的年份格式
        for (size_t i = 0; i < BITSTREAM_HEADER_SIZE - 20; i++) {
            if (header[i] == '2' && header[i+1] == '0' &&
                header[i+2] >= '0' && header[i+2] <= '9' &&
                header[i+3] >= '0' && header[i+3] <= '9') {

                // 提取可能的时间字符串
                size_t len = 0;
                while (i + len < BITSTREAM_HEADER_SIZE &&
                       header[i + len] >= ' ' && header[i + len] <= '~' &&
                       len < buf_size - 1) {
                    len++;
                }

                if (len > 8) {  // 确保有足够的长度
                    memcpy(date_time, &header[i], len);
                    date_time[len] = '\0';
                    found = 1;
                    break;
                }
            }
        }
    }

    return found ? 0 : -1;
}

// 打印bit文件头部的原始内容（用于调试）
void print_bitfile_header(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("无法打开文件: %s\n", filename);
        return;
    }

    uint8_t header[BITSTREAM_HEADER_SIZE];
    size_t bytes_read = fread(header, 1, BITSTREAM_HEADER_SIZE, file);
    fclose(file);

    printf("Bit文件头部内容（前%d字节）:\n", BITSTREAM_HEADER_SIZE);
    printf("========================================\n");

    for (int i = 0; i < bytes_read; i++) {
        if (header[i] >= 32 && header[i] <= 126) {
            printf("%c", header[i]);
        } else {
            printf(".");
        }

        if ((i + 1) % 64 == 0) {
            printf("\n");
        }
    }
    printf("\n========================================\n");
}

int main(int argc, char* argv[]) {
    // if (argc != 2) {
    //     printf("使用方法: %s <bit文件名>\n", argv[0]);
    //     printf("示例: %s design.bit\n", argv[0]);
    //     return 1;
    // }

    const char *filename = "top_ioddr.bit";
    // const char* filename = argv[1];
    char date_time[256] = {0};

    printf("正在分析bit文件: %s\n", filename);

    // 首先打印头部内容用于调试
    printf("\n正在解析文件头部...\n");
    print_bitfile_header(filename);

    // 提取编译时间
    if (extract_build_time(filename, date_time, sizeof(date_time)) == 0) {
        printf("\n编译时间信息: %s\n", date_time);
    } else {
        printf("\n无法找到编译时间信息\n");
        printf("请检查上面的头部输出，手动查找日期时间模式\n");
    }

    return 0;
}