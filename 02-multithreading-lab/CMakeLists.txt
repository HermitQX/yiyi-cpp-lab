cmake_minimum_required(VERSION 3.16)
project(mt_image LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(OpenCV REQUIRED)

add_executable(mt_image main.cpp)
target_compile_options(mt_image PRIVATE -pipe -O2)
target_link_libraries(mt_image PRIVATE opencv_core opencv_imgproc)

add_executable(mutex_demo mutex_demo.cpp)
target_compile_options(mutex_demo PRIVATE -pipe -O2)