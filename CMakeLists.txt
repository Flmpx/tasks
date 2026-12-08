cmake_minimum_required(VERSION 3.28.3)

project(tasks)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

# 获取依赖库
include(FetchContent)
FetchContent_Declare(
    hmfocx
    GIT_REPOSITORY https://github.com/Flmpx/hmfocx.git
    GIT_TAG v0.16.0
)
FetchContent_Declare(
    flJson
    GIT_REPOSITORY https://github.com/Flmpx/flJson.git
    GIT_TAG v0.3.0
)
FetchContent_MakeAvailable(hmfocx)
FetchContent_MakeAvailable(flJson)


file(GLOB TKS_CORE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/src/*.c") # 核心文件
file(GLOB TKS_CMD "${CMAKE_CURRENT_SOURCE_DIR}/src/cmd/src/*.c") # 解析命令行文件
file(GLOB TKS_TOOLS "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/src/*.c") # 工具函数文件

set(TKS_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c") # 入口文件


# 构建 `tasks` 可执行文件
add_executable(tks)
target_sources(tks
    PRIVATE
        ${TKS_CORE}
    PRIVATE
        ${TKS_CMD}
    PRIVATE
        ${TKS_TOOLS}
    PRIVATE
        ${TKS_MAIN}
)

# 链接 hmfocx 和 flJson
target_link_libraries(tks
    PRIVATE 
        hmfocx
    PRIVATE
        flJson
)
