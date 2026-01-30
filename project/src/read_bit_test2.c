/**
  ******************************************************************************
  * @file           : read_bit_test2.c
  * @author         : frank
  * @brief          : TODO 描述该文件的功能
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

#define BITSTREAM_HEADER_SIZE 512  // 增加头部大小以获取更多信息

typedef struct {
    char build_date[64];
    char build_time[64];
    char vivado_version[128];
    char design_name[128];
} BitfileInfo;

// 去除字符串前后的空白字符
char* trim_whitespace(char* str) {
    if (!str) return NULL;

    // 去除前导空白
    char* start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    // 如果整个字符串都是空白
    if (*start == '\0') {
        str[0] = '\0';
        return str;
    }

    // 去除尾部空白
    char* end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }
    *(end + 1) = '\0';

    // 移动字符串到开头
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }

    return str;
}

// 从bit文件中提取所有信息
int extract_bitfile_info(const char* filename, BitfileInfo* info) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("无法打开文件: %s\n", filename);
        return -1;
    }

    // 初始化结构体
    memset(info, 0, sizeof(BitfileInfo));

    // 读取文件头部
    uint8_t header[BITSTREAM_HEADER_SIZE];
    size_t bytes_read = fread(header, 1, BITSTREAM_HEADER_SIZE, file);
    fclose(file);

    if (bytes_read < BITSTREAM_HEADER_SIZE) {
        printf("文件太小或读取错误\n");
        return -1;
    }

    int found_count = 0;

    // 将头部转换为字符串以便搜索
    char header_str[BITSTREAM_HEADER_SIZE + 1];
    memcpy(header_str, header, BITSTREAM_HEADER_SIZE);
    header_str[BITSTREAM_HEADER_SIZE] = '\0';

    // 搜索各种信息模式
    char* search_ptr = header_str;

    while (search_ptr < header_str + BITSTREAM_HEADER_SIZE) {
        // 搜索编译日期
        if (strlen(info->build_date) == 0) {
            char* date_patterns[] = {
                "Built on",
                "Date:",
                "Build Date:",
                "Generated on",
                "Creation Date:"
            };

            for (int i = 0; i < sizeof(date_patterns) / sizeof(date_patterns[0]); i++) {
                char* found = strstr(search_ptr, date_patterns[i]);
                if (found) {
                    char* date_start = found + strlen(date_patterns[i]);
                    // 跳过分隔符
                    while (*date_start && (*date_start == ' ' || *date_start == ':' || *date_start == '\t')) {
                        date_start++;
                    }

                    // 提取到行尾
                    char* date_end = date_start;
                    while (*date_end && *date_end != '\n' && *date_end != '\r') {
                        date_end++;
                    }

                    size_t len = date_end - date_start;
                    if (len > 0 && len < sizeof(info->build_date)) {
                        strncpy(info->build_date, date_start, len);
                        info->build_date[len] = '\0';
                        trim_whitespace(info->build_date);
                        found_count++;
                        break;
                    }
                }
            }
        }

        // 搜索编译时间
        if (strlen(info->build_time) == 0) {
            char* time_patterns[] = {
                "Time:",
                "Build Time:",
                "at ",
                "Time :"
            };

            for (int i = 0; i < sizeof(time_patterns) / sizeof(time_patterns[0]); i++) {
                char* found = strstr(search_ptr, time_patterns[i]);
                if (found) {
                    char* time_start = found + strlen(time_patterns[i]);
                    // 跳过分隔符
                    while (*time_start && (*time_start == ' ' || *time_start == ':' || *time_start == '\t')) {
                        time_start++;
                    }

                    // 提取到行尾或下一个分隔符
                    char* time_end = time_start;
                    while (*time_end && *time_end != '\n' && *time_end != '\r' && *time_end != ' ') {
                        time_end++;
                    }

                    size_t len = time_end - time_start;
                    if (len > 0 && len < sizeof(info->build_time)) {
                        strncpy(info->build_time, time_start, len);
                        info->build_time[len] = '\0';
                        trim_whitespace(info->build_time);
                        found_count++;
                        break;
                    }
                }
            }
        }

        // 搜索Vivado版本
        if (strlen(info->vivado_version) == 0) {
            char* version_patterns[] = {
                "Vivado",
                "Release",
                "Version",
                "vivado"
            };

            for (int i = 0; i < sizeof(version_patterns) / sizeof(version_patterns[0]); i++) {
                char* found = strstr(search_ptr, version_patterns[i]);
                if (found) {
                    // 检查是否是完整的版本信息
                    char* version_start = found;
                    char* version_end = version_start;

                    // 提取完整的版本信息行
                    while (version_end > version_start && *(version_end-1) != '\n' && version_end > header_str) {
                        version_end--;
                    }
                    version_end = version_start;
                    while (*version_end && *version_end != '\n' && *version_end != '\r') {
                        version_end++;
                    }

                    size_t len = version_end - version_start;
                    if (len > 5 && len < sizeof(info->vivado_version)) {
                        // 检查是否包含版本号（数字和点）
                        int has_version = 0;
                        for (size_t j = 0; j < len; j++) {
                            if (version_start[j] == '.' || isdigit(version_start[j])) {
                                has_version = 1;
                                break;
                            }
                        }

                        if (has_version) {
                            strncpy(info->vivado_version, version_start, len);
                            info->vivado_version[len] = '\0';
                            trim_whitespace(info->vivado_version);
                            found_count++;
                            break;
                        }
                    }
                }
            }
        }

        // 搜索设计名称
        if (strlen(info->design_name) == 0) {
            char* design_patterns[] = {
                "Design",
                "File",
                "Part:",
                "Device:"
            };

            for (int i = 0; i < sizeof(design_patterns) / sizeof(design_patterns[0]); i++) {
                char* found = strstr(search_ptr, design_patterns[i]);
                if (found) {
                    char* design_start = found;
                    char* design_end = design_start;
                    while (*design_end && *design_end != '\n' && *design_end != '\r') {
                        design_end++;
                    }

                    size_t len = design_end - design_start;
                    if (len > 0 && len < sizeof(info->design_name)) {
                        strncpy(info->design_name, design_start, len);
                        info->design_name[len] = '\0';
                        trim_whitespace(info->design_name);
                        found_count++;
                        break;
                    }
                }
            }
        }

        search_ptr += 64; // 每次移动一定距离继续搜索
    }

    return found_count;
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

    // 以可读格式打印
    for (int i = 0; i < bytes_read; i++) {
        if (header[i] >= 32 && header[i] <= 126) {
            printf("%c", header[i]);
        } else if (header[i] == '\n') {
            printf("\n");
        } else if (header[i] == '\r') {
            // 忽略回车符
        } else {
            printf(".");
        }
    }
    printf("\n========================================\n");
}

// 打印提取到的信息
void print_bitfile_info(const BitfileInfo* info) {
    printf("\n=== Bit文件信息 ===\n");

    if (strlen(info->build_date) > 0) {
        printf("编译日期: %s\n", info->build_date);
    } else {
        printf("编译日期: 未找到\n");
    }

    if (strlen(info->build_time) > 0) {
        printf("编译时间: %s\n", info->build_time);
    } else {
        printf("编译时间: 未找到\n");
    }

    if (strlen(info->vivado_version) > 0) {
        printf("Vivado版本: %s\n", info->vivado_version);
    } else {
        printf("Vivado版本: 未找到\n");
    }

    if (strlen(info->design_name) > 0) {
        printf("设计信息: %s\n", info->design_name);
    } else {
        printf("设计信息: 未找到\n");
    }
    printf("===================\n");
}

int main(int argc, char* argv[]) {
    // if (argc != 2) {
    //     printf("使用方法: %s <bit文件名>\n", argv[0]);
    //     printf("示例: %s design.bit\n", argv[0]);
    //     return 1;
    // }

    const char *filename = "top_ioddr.bit";
    // const char* filename = argv[1];
    BitfileInfo info;

    printf("正在分析bit文件: %s\n", filename);

    // 首先打印头部内容用于调试
    printf("\n正在解析文件头部...\n");
    print_bitfile_header(filename);

    // 提取所有信息
    int found_count = extract_bitfile_info(filename, &info);

    if (found_count > 0) {
        print_bitfile_info(&info);
        printf("\n成功提取 %d 个信息字段\n", found_count);
    } else {
        printf("\n无法找到有效的信息字段\n");
        printf("请检查上面的头部输出，手动查找相关信息\n");

        // 提供调试建议
        printf("\n调试建议:\n");
        printf("1. 使用命令: strings %s | head -20\n", filename);
        printf("2. 检查头部输出中的日期、时间、版本相关字符串\n");
        printf("3. 根据实际格式修改搜索模式\n");
    }

    return 0;
}