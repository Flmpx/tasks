#include "../include/getnum.h"

#include <stdlib.h>
#include <errno.h>
#include <limits.h>

/* 解析字符串为 `long` 类型整数 */
enum ret get_long(const char* arg, long* l) {
    char* endptr = NULL;
    errno = 0;
    
    errno = 0;
    long tmp_l = strtol(arg, &endptr, 10);
    
    int errnm = errno;
    errno = 0;
    
    if (*endptr != '\0') {
        return ret_ernum;
    }
    
    if (errnm != 0) {
        if (errnm == ERANGE) {
            return ret_nrange;
        } else {
            return ret_in;
        }
    }
    
    *l = tmp_l;
    
    return ret_suc;
}

/* 解析字符串为 `int` 类型整数 */
enum ret get_int(const char* arg, int* i) {
    long l;
    enum ret ret = get_long(arg, &l);

    if (ret != ret_suc) {
        return ret;
    }

    if (l < INT_MIN || l > INT_MAX) {
        return ret_nrange;
    }

    *i = l;

    return ret_suc;
}
