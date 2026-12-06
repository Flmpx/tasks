cmake_minimum_required(VERSION 3.28.3)

project(tasks)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

# 是否使用 ssh 来拉取依赖库
option(TASK_USE_SSH_GET_DEPEND OFF)
if(TASK_USE_SSH_GET_DEPEND)
    set(HMFOCX_URL "git@github.com:Flmpx/hmfocx.git")
    set(FLJSON_URL "git@github.com:Flmpx/flJson.git")
else()
    set(HMFOCX_URL "https://github.com/Flmpx/hmfocx.git")    

    set(FLJSON_URL "https://github.com/Flmpx/flJson.git")    
    option(FLJSON_USE_SSH_GET_DEPEND ON) # flJson 拉取依赖库时使用 ssh 也需要开启对应的选项
endif()


# 获取依赖库
include(FetchContent)
FetchContent_Declare(
    hmfocx
    GIT_REPOSITORY ${HMFOCX_URL}
    GIT_TAG v0.16.0
)
FetchContent_Declare(
    flJson
    GIT_REPOSITORY ${FLJSON_URL}
    GIT_TAG v0.3.0
)
FetchContent_MakeAvailable(hmfocx)
FetchContent_MakeAvailable(flJson)


file(GLOB TKS_CORE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/*.c") # 核心文件
file(GLOB TKS_CMD "${CMAKE_CURRENT_SOURCE_DIR}/src/cmd/*.c") # 解析命令行文件
file(GLOB TKS_ERROR "${CMAKE_CURRENT_SOURCE_DIR}/src/error/*.c") # 错误信息文件

# 入口文件
set(TKS_MAIN "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")


# 构建 `tasks` 可执行文件
add_executable(tks)
target_sources(tks
    PRIVATE
        ${TKS_CORE}
    PRIVATE
        ${TKS_CMD}
    PRIVATE
        ${TKS_ERROR}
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
