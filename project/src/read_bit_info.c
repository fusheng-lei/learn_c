/**
  ******************************************************************************
  * @file           : read_bit_info.c
  * @author         : frank
  * @brief          : 读取bit文件的头部信息
  * @version        : 1.0
  * @attention      : None
  * @date           : 2025/10/24
  ******************************************************************************
  */
// read_vivado_bit_robust.c
// Windows: gcc -o read_vivado_bit_robust.exe read_vivado_bit_robust.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PREVIEW_BYTES 256

// my_memfind: 在 haystack 中查找 needle（等价 memmem）
void *my_memfind(const void *haystack, size_t haystack_len,
                 const void *needle, size_t needle_len)
{
    if (!haystack || !needle || needle_len == 0 || haystack_len < needle_len) return NULL;
    const unsigned char *h = (const unsigned char*)haystack;
    const unsigned char *n = (const unsigned char*)needle;
    for (size_t i = 0; i <= haystack_len - needle_len; ++i) {
        if (memcmp(h + i, n, needle_len) == 0) return (void*)(h + i);
    }
    return NULL;
}

void print_preview(const unsigned char *buf, size_t size) {
    size_t preview = size < PREVIEW_BYTES ? size : PREVIEW_BYTES;
    printf("---- 前 %zu 字节预览 ----\n", preview);
    for (size_t off = 0; off < preview; off += 16) {
        printf("%08zx: ", off);
        for (size_t j = 0; j < 16; ++j) {
            if (off + j < preview) printf("%02x ", buf[off + j]);
            else printf("   ");
        }
        printf("  ");
        for (size_t j = 0; j < 16; ++j) {
            if (off + j < preview) {
                unsigned char ch = buf[off + j];
                putchar(isprint(ch) ? ch : '.');
            } else putchar(' ');
        }
        putchar('\n');
    }
    printf("--------------------------\n\n");
}

// 从 pos 开始，跳过非字母数字（允许 '/'和':' 和 '_' 作为日期/时间组成），返回第一个有效字符的位置或 NULL
const unsigned char *skip_to_token(const unsigned char *buf, const unsigned char *end) {
    const unsigned char *p = buf;
    while (p < end) {
        unsigned char c = *p;
        if (isalnum(c) || c == '/' || c == ':' || c == '-' || c == '_' ) return p;
        p++;
    }
    return NULL;
}

// 从 start 开始读取 token（字母数字和常见分隔符），直到遇到终止条件
// 特别处理：如果发现 ".b" / ".c" / ".d" / ".e"（即 dot + tag）则停止（不把该 dot 包入结果）
char *read_token(const unsigned char *start, const unsigned char *end) {
    if (!start || start >= end) return NULL;
    const unsigned char *p = start;
    // token 包含这些字符
    while (p < end) {
        unsigned char c = *p;
        // 如果遇到 dot + tag (比如 ".b" / ".c" / ".d" / ".e")，停止（不包含 dot）
        if (c == '.' && (p + 1) < end && (*(p+1) == 'b' || *(p+1) == 'c' || *(p+1) == 'd' || *(p+1) == 'e')) {
            break;
        }
        // 终止符：分号 或 非可打印（控制字符）或连续两个点（..）也可视为分隔
        if (c == ';' || !isprint(c)) break;
        // 如果遇到 '.' that is followed by space or non-printable, treat as terminator (end of token)
        if (c == '.' && (p + 1 == end || !isprint(*(p+1)) || isspace(*(p+1)))) break;
        p++;
    }
    size_t len = p - start;
    if (len == 0) return NULL;
    char *out = (char*)malloc(len + 1);
    if (!out) return NULL;
    memcpy(out, start, len);
    out[len] = '\0';
    return out;
}

// 在缓冲区中向前搜索字符 tag（单字节），最多向前 search_window 字节，返回指向 tag 后第一个字节的位置或 NULL
const unsigned char *search_backwards_for_tag(const unsigned char *buf, size_t buf_len,
                                              const unsigned char *from, unsigned char tag, size_t search_window) {
    const unsigned char *start = buf;
    const unsigned char *p = from;
    size_t count = 0;
    while (p > start && count < search_window) {
        p--;
        count++;
        if (*p == tag) return p + 1;
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("用法: %s <bit文件路径>\n", argv[0]);
        return 1;
    }
    // const char *path = "top_ioddr.bit";
    const char* path = argv[1];
    FILE *fp = fopen(path, "rb");
    if (!fp) { perror("无法打开文件"); return 1; }
    if (fseek(fp, 0, SEEK_END) != 0) { perror("fseek"); fclose(fp); return 1; }
    long filesize = ftell(fp);
    rewind(fp);
    if (filesize <= 0) { fprintf(stderr, "空文件或读取大小失败\n"); fclose(fp); return 1; }
    unsigned char *buf = (unsigned char*)malloc(filesize);
    if (!buf) { fprintf(stderr, "内存分配失败\n"); fclose(fp); return 1; }
    if (fread(buf, 1, filesize, fp) != (size_t)filesize) { fprintf(stderr, "读取文件失败\n"); free(buf); fclose(fp); return 1; }
    fclose(fp);

    printf("===========================================\n");
    printf(" Vivado Bit 文件信息提取（鲁棒版）\n");
    printf(" 文件: %s\n", path);
    printf(" 文件大小: %ld 字节\n", filesize);
    printf("===========================================\n\n");

    print_preview(buf, filesize);

    // 1) 先找 Version=
    const char *ver_key = "Version=";
    unsigned char *ver_pos = (unsigned char*)my_memfind(buf, filesize, ver_key, strlen(ver_key));
    char *version = NULL;
    unsigned char *ver_token_start = NULL;
    if (ver_pos) {
        const unsigned char *p = ver_pos + strlen(ver_key);
        const unsigned char *token_start = skip_to_token(p, buf + filesize);
        if (token_start) {
            ver_token_start = (unsigned char*)token_start;
            // 读取直到 ; 或遇到 ".b" ".c" 等标记
            version = read_token(token_start, buf + filesize);
        }
    }

    // 2) 在 Version 附近向前查找 a（模块名）
    char *module = NULL;
    if (ver_pos) {
        // 向前搜索 'a'（ASCII 0x61），window 512 字节或到文件头
        size_t window = 512;
        unsigned char *a_after = (unsigned char*)search_backwards_for_tag(buf, filesize, ver_pos, 'a', window);
        if (a_after) {
            // 跳过非字母数字，读取 token
            const unsigned char *tok = skip_to_token(a_after, buf + filesize);
            module = read_token(tok ? tok : a_after, buf + filesize);
        }
    }
    // 如果上面失败，尝试全文件搜索 "a." 或 "a+" 等模式的第一个出现
    if (!module) {
        // 找 "a." 或 "a+" 或 "a," 或 "a " 这类
        for (size_t i = 0; i + 1 < (size_t)filesize; ++i) {
            if (buf[i] == 'a' && (buf[i+1] == '.' || buf[i+1] == '+' || buf[i+1] == ',' || isspace(buf[i+1])) ) {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                if (tok) {
                    module = read_token(tok, buf + filesize);
                    if (module) break;
                }
            }
        }
    }

    // 3) 找 b（器件型号）— 优先在 Version 后面搜索
    char *device = NULL;
    if (ver_pos) {
        unsigned char *search_start = ver_pos + strlen(ver_key);
        // 在接下来的 512 字节内找 'b'
        unsigned char *bpos = NULL;
        size_t max_scan = 512;
        for (size_t i = 0; i < max_scan && (search_start + i) < (buf + filesize); ++i) {
            if (*(search_start + i) == 'b') { bpos = search_start + i; break; }
        }
        if (bpos) {
            // 跳过 any '.' 或非-alnum chars, 找到第一个 alnum 开始读 token
            const unsigned char *tok = skip_to_token(bpos + 1, buf + filesize);
            device = read_token(tok ? tok : bpos + 1, buf + filesize);
        }
    }
    // 如果仍未找到，从整个文件找第一次出现 "b.."、"b."、"b:" 后面的 token
    if (!device) {
        for (size_t i = 0; i + 1 < (size_t)filesize; ++i) {
            if (buf[i] == 'b' && (buf[i+1] == '.' || buf[i+1] == ':' || buf[i+1] == ' ' || buf[i+1] == '.')) {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                device = read_token(tok ? tok : buf + i + 1, buf + filesize);
                if (device) break;
            }
        }
    }

    // 4) 找 c (日期) 和 d (时间)
    char *date = NULL, *time_str = NULL;
    // 优先在 Version 后面搜索
    if (ver_pos) {
        unsigned char *search_start = ver_pos + strlen(ver_key);
        // scan forward for 'c' and 'd' in next 1024 bytes
        size_t max_scan = 1024;
        for (size_t i = 0; i < max_scan && (search_start + i) < (buf + filesize); ++i) {
            unsigned char ch = *(search_start + i);
            if (ch == 'c' && !date) {
                const unsigned char *tok = skip_to_token(search_start + i + 1, buf + filesize);
                date = read_token(tok ? tok : search_start + i + 1, buf + filesize);
            } else if (ch == 'd' && !time_str) {
                const unsigned char *tok = skip_to_token(search_start + i + 1, buf + filesize);
                time_str = read_token(tok ? tok : search_start + i + 1, buf + filesize);
            }
            if (date && time_str) break;
        }
    }
    // 若仍未找到，做全文件查找第一个 'c' 和 'd'
    if (!date) {
        for (size_t i = 0; i + 1 < (size_t)filesize; ++i) {
            if (buf[i] == 'c') {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                date = read_token(tok ? tok : buf + i + 1, buf + filesize);
                if (date) break;
            }
        }
    }
    if (!time_str) {
        for (size_t i = 0; i + 1 < (size_t)filesize; ++i) {
            if (buf[i] == 'd') {
                const unsigned char *tok = skip_to_token(buf + i + 1, buf + filesize);
                time_str = read_token(tok ? tok : buf + i + 1, buf + filesize);
                if (time_str) break;
            }
        }
    }

    // 5) 查找 'e' 标志作为 bitstream 起点（寻找 "e." 或 "e:" 的位置）
    long bit_offset = -1;
    for (size_t i = 0; i + 1 < (size_t)filesize; ++i) {
        if (buf[i] == 'e' && (buf[i+1] == '.' || buf[i+1] == ':' || buf[i+1] == '\x00' || buf[i+1] == '\n')) {
            bit_offset = (long)i;
            break;
        }
    }

    long bit_size = (bit_offset >= 0) ? (filesize - bit_offset) : 0;

    // 输出结果
    printf("---- 解析结果 ----\n");
    printf("模块名 (a):    %s\n", module ? module : "(未找到)");
    printf("版本号:        %s\n", version ? version : "(未找到)");
    printf("器件型号 (b):  %s\n", device ? device : "(未找到)");
    printf("编译日期 (c):  %s\n", date ? date : "(未找到)");
    printf("编译时间 (d):  %s\n", time_str ? time_str : "(未找到)");
    if (bit_offset >= 0) {
        printf("比特流起始偏移 (e): %ld (估计比特流大小: %ld 字节)\n", bit_offset, bit_size);
    } else {
        printf("未检测到 'e' 标志，比特流起点未知\n");
    }
    printf("------------------\n");

    // 释放
    free(buf);
    free(version);
    free(module);
    free(device);
    free(date);
    free(time_str);

#ifdef _WIN32
    system("pause");
#endif
    return 0;
}
