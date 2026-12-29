cmake_minimum_required(VERSION 3.16)#设置最低版本
project(raii_move LANGUAGES CXX)#设置支持语言
set(CMAKE_CXX_STANDARD 17)#开启cpp17标注
set(CMAKE_CXX_STANDARD_REQUIRED ON)#强制开启17标注
add_executable(raii_move main.cpp)#把main编译为rail_move.exe程序
target_compile_options(raii_move PRIVATE -pipe)#编译直接走内存，不用走临时文件防止因为中文名字出错

add_executable(shared_mat shared_mat.cpp)
target_compile_options(shared_mat PRIVATE -pipe)#编译直接走内存，不用走临时文件防止因为中文名字出错
