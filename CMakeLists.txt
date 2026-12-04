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


# 实现文件
file(GLOB T_CORE_SRC "src/core/*.c")
set(T_MAIN_SRC "src/main.c")


# 构建 `tasks` 可执行文件
add_executable(tasks)
target_sources(tasks
    PRIVATE
        ${T_CORE_SRC}
    PRIVATE
        ${T_MAIN_SRC}
)

# 链接 hmfocx 和 flJson
target_link_libraries(tasks
    PRIVATE 
        hmfocx
    PRIVATE
        flJson
)
