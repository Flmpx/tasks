#include "../include/error.h"

#include <stdlib.h>

/* 获取错误码对应的错误信息 */
const char* get_error_s(enum ret err) {
    const char* ret_str = NULL;
    switch (err) {
        case ret_mem:   ret_str = "alloc failed"; break;
        case ret_nono:  ret_str = "the number of task is non-existent"; break;
        case ret_notag: ret_str = "tag is non-existent"; break;
        case ret_np:    ret_str = "parameter is invalid pointer"; break;
        case ret_de:    ret_str = "data error"; break;
        case ret_suc:   ret_str = "success run"; break;
        case ret_ver:   ret_str = "version not compatible"; break;
        case ret_in:    ret_str = "inner error"; break;
        case ret_cmd:   ret_str = "command is error"; break;
        case ret_es:    ret_str = "string is empty"; break;
        case ret_cdir:  ret_str = "dirctory create failed when initial"; break;
        case ret_cex:   ret_str = "file is existed when initial"; break;
        case ret_ernum: ret_str = "content is not a number"; break;
        case ret_nrange:ret_str = "number overflow"; break;
        default:        ret_str = NULL; break;
    }

    return ret_str;
}