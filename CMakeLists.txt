cmake_minimum_required(VERSION 3.25)
project(main LANGUAGES CXX C)

#----------- 二、交叉编译支持（完全对标 Makefile CROSS_COMPILE）-----------
#   1. 命令行传进来：  cmake -B build -DCROSS_COMPILE=arm-linux-gnueabihf-
#   2. 不传就空串，自动用本机 gcc/g++
if(DEFINED CROSS_COMPILE)
    set(CMAKE_C_COMPILER   ${CROSS_COMPILE}gcc)
    set(CMAKE_CXX_COMPILER ${CROSS_COMPILE}g++)
endif()

#----------- 三、libgpiod 一键获取（对标 CXXFLAGS / LDFLAGS）-----------
find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED libgpiod)

#----------- 四、自动搜集所有 .c /.cpp 文件（后续随意加）-----------
file(GLOB_RECURSE SRCS CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/*.c
     ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# 手工剔除 build 目录里误扫的文件（如果有）
list(FILTER SRCS EXCLUDE REGEX ".*/build/.*")

#----------- 五、生成最终可执行文件（名字固定叫 main，对标 TARGET）-----------
add_executable(main ${SRCS})

#  把头文件目录和库链接进去
target_include_directories(main PRIVATE ${GPIOD_INCLUDE_DIRS})
target_link_libraries(main PRIVATE ${GPIOD_LIBRARIES})

#  保持原来的警告/调试级别
target_compile_options(main PRIVATE -Wall -g)

#----------- 六、安装规则（对标 install 目标）-----------
install(TARGETS main DESTINATION bin)

#----------- 七、卸载目标（可选，一行命令）-----------
#   用法：cmake --build build --target uninstall
if(NOT TARGET uninstall)
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake_uninstall.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
        IMMEDIATE @ONLY)
    add_custom_target(uninstall
        COMMAND ${CMAKE_COMMAND} -P
        ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake)
endif()