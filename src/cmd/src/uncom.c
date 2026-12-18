#include "../include/uncom.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../../core/include/tks.h"
#include "../../tools/include/ptk.h"
#include "../../tools/include/getnum.h"

#include <hm_arr.h>

#include <string.h>
#include <unistd.h>

/* 打印 `uncom` 的帮助信息 */
static void cmd_uncom_help(FILE* out) {
    fprintf(out, "Usage[uncom]: tks uncom [-n <No>]\n");
    fprintf(out, "                        [-n <No>] -- the unique number of the task\n");
}

/* 将指定 `序号 No` 任务的状态改成 `未完成` */
static enum ret change_stat(hm_arr* tks, const char* arg) {
    enum ret ret = ret_success;
    
    int No = -1;
    ret = get_int(arg, &No);
    if (ret != ret_success) {
        if (ret == ret_number_overflow) {
            printf("[%s] is overflow\n", arg);
        } else if (ret == ret_not_a_number) {
            printf("[%s] isn't a number\n", arg);
        }
        return ret;
    }

    struct tk* tk = tks_get(tks, No);
    if (tk == NULL) {
        return ret_task_not_found;
    }

    tk->stat = tk_stat_ing;

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        return ret;
    }
    
    ptk(tk, true);

    return ret_success;
}

/* 解析 `tks uncom` */
enum ret cmd_uncom(int argc, char* argv[]) {
    enum ret ret = ret_success;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        return ret;
    }

    char* No = NULL;
    char opt;
    while ((opt = getopt(argc, argv, ":n:")) != -1) {
        switch (opt) {
            case 'n': No = optarg; break;
            case '?': {
                printf("Unknown option [%c]\n", optopt);
                cmd_uncom_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }

            case ':': {
                printf("[-%c] missing argument\n", optopt);
                cmd_uncom_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }
        }
    }

    if (optind < argc) {
        printf("Unknown argument [%s]\n", argv[optind]);
        cmd_uncom_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    if (No == NULL) {
        printf("Miss option [-n]\n");
        cmd_uncom_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    ret = change_stat(&tks, No);
    if (ret != ret_success) {
        goto clean;
    }

clean:
    hm_arr_free(&tks);

    return ret;
}