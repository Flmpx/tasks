#include "../include/init.h"
#include "../../core/include/file.h"

#include <hm_arr.h>

#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>

/* 初始化 */
enum ret cmd_init() {
    errno = 0;
    if (mkdir("./.tasks", 0775) == -1 && errno != EEXIST) {
        return ret_dir_create_failed;
    }

    errno = 0;
    FILE* fout = fopen(TKS_FILE_DIR, "wx");
    if (fout == NULL) {
        if (errno == EEXIST) {
            return ret_file_exists;
        } else {
            return ret_internal_error;
        }
    }

    hm_arr tks;
    hm_arr_init(&tks, 0, NULL);
    
    enum ret ret = save(&tks, TKS_FILE_DIR);
    fclose(fout);

    return ret;
}