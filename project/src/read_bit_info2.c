/**
  ******************************************************************************
  * @file           : read_bit_info2.c
  * @author         : frank
  * @brief          : TODO 描述该文件的功能
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */
/*
 * Vivado bit 文件信息提取工具（简洁易懂版）
 * -------------------------------------------------------
 * 功能:
 *   1. 打印 bit 文件前 256 字节内容（HEX + ASCII）
 *   2. 提取以下信息：
 *        a. 模块名（a 后面）
 *        b. 版本号（Version= 后面）
 *        c. 器件型号（b 后面）
 *        d. 编译日期（c 后面）
 *        e. 编译时间（d 后面）
 *   3. 计算比特流在文件中的起始偏移（e 标志）和大小
 *
 * 使用方法:
 *   在 Windows 命令行中执行:
 *      gcc -o read_vivado_bit_simple.exe read_vivado_bit_simple.c
 *      read_vivado_bit_simple.exe mydesign.bit
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PREVIEW_BYTES 256  // 打印文件前 256 字节用于调试观察

//-----------------------------------------------------
// 自定义字节搜索函数，功能等价于 GNU 的 memmem()
// 在 haystack 中查找 needle 的第一次出现
//-----------------------------------------------------
void *my_memfind(const void *haystack, size_t haystack_len,
                 const void *needle, size_t needle_len)
{
    if (!haystack || !needle || needle_len == 0 || haystack_len < needle_len)
        return NULL;

    const unsigned char *h = (const unsigned char *)haystack;
    const unsigned char *n = (const unsigned char *)needle;

    for (size_t i = 0; i <= haystack_len - needle_len; i++)
    {
        if (memcmp(h + i, n, needle_len) == 0)
            return (void *)(h + i);
    }
    return NULL;
}

//-----------------------------------------------------
// 打印文件前 PREVIEW_BYTES 字节的 HEX + ASCII 内容
//-----------------------------------------------------
void print_preview(const unsigned char *buf, size_t size)
{
    size_t preview = size < PREVIEW_BYTES ? size : PREVIEW_BYTES;
    printf("---- 文件前 %zu 字节预览 ----\n", preview);

    for (size_t off = 0; off < preview; off += 16)
    {
        printf("%08zx: ", off);

        // 打印16字节的十六进制
        for (size_t j = 0; j < 16; ++j)
        {
            if (off + j < preview)
                printf("%02x ", buf[off + j]);
            else
                printf("   ");
        }

        printf("  ");

        // 打印可显示字符，否则用点号代替
        for (size_t j = 0; j < 16; ++j)
        {
            if (off + j < preview)
            {
                unsigned char ch = buf[off + j];
                putchar(isprint(ch) ? ch : '.');
            }
            else
                putchar(' ');
        }

        putchar('\n');
    }

    printf("----------------------------------------\n\n");
}

//-----------------------------------------------------
// 跳过非字母/数字的字符，找到第一个有效字符的位置
//-----------------------------------------------------
const unsigned char *skip_to_token(const unsigned char *buf, const unsigned char *end)
{
    while (buf < end)
    {
        unsigned char c = *buf;
        if (isalnum(c) || c == '/' || c == ':' || c == '-' || c == '_')
            return buf; // 找到有效字符
        buf++;
    }
    return NULL;
}

//-----------------------------------------------------
// 从 start 开始读取一个字符串 token，直到遇到分隔符
// 终止条件包括：';'、控制字符、或标记 ".b" ".c" ".d" ".e"
//-----------------------------------------------------
char *read_token(const unsigned char *start, const unsigned char *end)
{
    if (!start || start >= end)
        return NULL;

    const unsigned char *p = start;

    while (p < end)
    {
        unsigned char c = *p;

        // 如果遇到 ".b" ".c" ".d" ".e" 表示下一个字段开始，停止读取
        if (c == '.' && (p + 1 < end) &&
            (p[1] == 'b' || p[1] == 'c' || p[1] == 'd' || p[1] == 'e'))
            break;

        // 如果遇到分号、非打印字符或两个点（..）也认为结束
        if (c == ';' || !isprint(c))
            break;

        p++;
    }

    size_t len = p - start;
    if (len == 0)
        return NULL;

    char *out = (char *)malloc(len + 1);
    memcpy(out, start, len);
    out[len] = '\0';
    return out;
}

//-----------------------------------------------------
// 主函数
//-----------------------------------------------------
int main(int argc, char *argv[])
{
    // if (argc != 2)
    // {
    //     printf("用法: %s <bit文件路径>\n", argv[0]);
    //     return 1;
    // }

    const char *path = "top_ioddr.bit";
    // 打开 bit 文件
    FILE *fp = fopen(path, "rb");
    if (!fp)
    {
        perror("无法打开文件");
        return 1;
    }

    // 获取文件大小
    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    rewind(fp);

    // 分配内存读取整个文件
    unsigned char *buf = (unsigned char *)malloc(filesize);
    fread(buf, 1, filesize, fp);
    fclose(fp);

    printf("===========================================\n");
    printf(" Vivado Bit 文件信息提取工具（简明版）\n");
    printf(" 文件: %s\n", argv[1]);
    printf(" 文件大小: %ld 字节\n", filesize);
    printf("===========================================\n\n");

    // 打印前 256 字节预览
    print_preview(buf, filesize);

    // ---------- 提取各字段信息 ----------
    char *module = NULL, *version = NULL, *device = NULL;
    char *date = NULL, *time_str = NULL;

    // 找到 Version= 关键字
    const char *ver_key = "Version=";
    unsigned char *ver_pos = (unsigned char *)my_memfind(buf, filesize, ver_key, strlen(ver_key));

    if (ver_pos)
    {
        // 读取版本号
        const unsigned char *p = ver_pos + strlen(ver_key);
        const unsigned char *token_start = skip_to_token(p, buf + filesize);
        version = read_token(token_start, buf + filesize);

        // 向前搜索模块名（a 后面）
        for (size_t i = (ver_pos - buf); i > 0; i--)
        {
            if (buf[i] == 'a')
            {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                module = read_token(tok, buf + filesize);
                if (module)
                    break;
            }
        }

        // 向后搜索器件型号（b 后面）
        for (size_t i = (ver_pos - buf); i < (size_t)filesize - 1; i++)
        {
            if (buf[i] == 'b')
            {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                device = read_token(tok, buf + filesize);
                if (device)
                    break;
            }
        }

        // 搜索日期（c 后面）
        for (size_t i = (ver_pos - buf); i < (size_t)filesize - 1; i++)
        {
            if (buf[i] == 'c')
            {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                date = read_token(tok, buf + filesize);
                if (date)
                    break;
            }
        }

        // 搜索时间（d 后面）
        for (size_t i = (ver_pos - buf); i < (size_t)filesize - 1; i++)
        {
            if (buf[i] == 'd')
            {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                time_str = read_token(tok, buf + filesize);
                if (time_str)
                    break;
            }
        }
    }

    // 查找比特流起始标志 e
    long bit_offset = -1;
    for (size_t i = 0; i + 1 < (size_t)filesize; i++)
    {
        if (buf[i] == 'e' && (buf[i + 1] == '.' || buf[i + 1] == ':'))
        {
            bit_offset = (long)i;
            break;
        }
    }

    long bit_size = (bit_offset >= 0) ? (filesize - bit_offset) : 0;

    // ---------- 打印结果 ----------
    printf("---- 提取结果 ----\n");
    printf("模块名 (a):    %s\n", module ? module : "(未找到)");
    printf("版本号:        %s\n", version ? version : "(未找到)");
    printf("器件型号 (b):  %s\n", device ? device : "(未找到)");
    printf("编译日期 (c):  %s\n", date ? date : "(未找到)");
    printf("编译时间 (d):  %s\n", time_str ? time_str : "(未找到)");
    if (bit_offset >= 0)
        printf("比特流起始偏移 (e): %ld (估计大小: %ld 字节)\n", bit_offset, bit_size);
    else
        printf("未检测到比特流标志 'e'\n");

    printf("-------------------\n");

    // 释放内存
    free(buf);
    free(module);
    free(version);
    free(device);
    free(date);
    free(time_str);

#ifdef _WIN32
    system("pause");
#endif

    return 0;
}
