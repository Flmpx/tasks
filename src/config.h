#ifndef TKS_CONFIG_H
#define TKS_CONFIG_H

#define TKS_VERSION_MAJOR 0
#define TKS_VERSION_MINOR 1
#define TKS_VERSION_PATCH 0

/* 版本信息 */
#define TKS_VERSION "0.1.0"

/* 程序存储的JSON文件的版本 */
#define TKS_JSON_VERSION 1


/* 函数返回值 */
enum ret {
    ret_suc     = 0,        /* 无事发生 */
    ret_mem     = 1,        /* 内存分配失败 */
    ret_nono    = 2,        /* 任务编号不存在 */
    ret_np      = 3,        /* 传入空指针 */
    ret_notag   = 4,        /* 标签不存在 */
    ret_ver     = 5,        /* 版本兼容性问题 */
    ret_de      = 6,        /* 数据异常 */
    ret_in      = 7,        /* 内部错误 */
    ret_cmd     = 8,        /* 命令错误 */
    ret_es      = 9,        /* 字符串为空 */
    ret_cdir    = 10,       /* 初始化时创建目录失败 */
    ret_cex     = 11,       /* 初始化时文件已经存在 */
    ret_ernum   = 12,       /* 输入的不是数字 */
    ret_nrange  = 13,       /* 输入的数字溢出 */
};

/* 颜色 */
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_DIM     "\033[2m"

/* 任务文件的存储位置 */
#define TKS_FILE_DIR "./.tasks/tks.json"

#define _XOPEN_SOURCE 700

#endif