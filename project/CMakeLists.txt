cmake_minimum_required(VERSION 4.0)
project(project C)

set(CMAKE_C_STANDARD 99)

#file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/Test/src)
#file(MAKE_DIRECTORY ${CMAKE_SOURCE_DIR}/Test/inc)

# 设置所有配置的输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/output")

add_executable(project main.c)

#add_executable(aaa Pointers_on_c/src/void_test.c)
#include_directories(include)
#点击下方窗口中的“GDB”，输入“disas”（disassemble）并回车，即可看到AT&T汇编指令。
#也可以改成Intel格式的汇编，输入set disassembly-flavor intel"并回车，在输入"disas"并回车。

#cmake_minimum_required(VERSION 3.28)
#project(cpp_learning)
#
#set(CMAKE_CXX_STANDARD 17) #不用改动
#
##递归遍历所有的cpp文件
#file (GLOB_RECURSE files *.c)
##
###将所有的cpp文件单独生成可执行文件
#foreach (file ${files})
#    string(REGEX REPLACE ".+/(.+)\\..*" "\\1" exe ${file})
#    add_executable (${exe} ${file})
#    message (\ \ \ \ --\ src/${exe}.c\ will\ be\ compiled\ to\ bin/${exe})
#endforeach ()