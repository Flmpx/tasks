#include "../include/error.h"

#include <stdlib.h>

/* 获取错误码对应的错误信息 */
const char* get_error_s(enum ret err) {
    const char* ret_str = NULL;
    switch (err) {
        case ret_success:           ret_str = "success"; break;
        case ret_alloc_failed:      ret_str = "memory allocation failed"; break;
        case ret_task_not_found:    ret_str = "task number does not exist"; break;
        case ret_null_pointer:      ret_str = "parameter is a null pointer"; break;
        case ret_tag_not_found:     ret_str = "tag does not exist"; break;
        case ret_version_mismatch:  ret_str = "version is not compatible"; break;
        case ret_data_error:        ret_str = "data error"; break;
        case ret_internal_error:    ret_str = "internal error"; break;
        case ret_invalid_command:   ret_str = "invalid command"; break;
        case ret_empty_string:      ret_str = "string is empty"; break;
        case ret_dir_create_failed: ret_str = "failed to create directory"; break;
        case ret_file_exists:       ret_str = "file already exists"; break;
        case ret_not_a_number:      ret_str = "content is not a number"; break;
        case ret_number_overflow:   ret_str = "number is out of range"; break;
        default:                    ret_str = NULL; break;
    }

    return ret_str;
}
