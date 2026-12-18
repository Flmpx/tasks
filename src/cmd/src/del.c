#include "../include/del.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../../core/include/tks.h"
#include "../../tools/include/ptk.h"
#include "../../tools/include/getnum.h"

#include <hm_arr.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

/* 打印 `del` 的帮助信息 */
static void cmd_del_help(FILE* out) {
    fprintf(out, "Usage[del]: tks del [-n <No>] [-y]\n");
    fprintf(out, "                    [-n <No>] -- the unique number of the task\n");
    fprintf(out, "                    [-y] -- delete the task without confirmation\n");
}

/* 将指定 `序号 No` 的任务删除 */
static enum ret del(hm_arr* tks, const char* arg, bool direct) {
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

    ptk(tk, true);

    if (!direct) {
        printf("Do you want to continue? [y/n] ");
    
        char choice[5] = "no";
        if (fgets(choice, 5, stdin) == NULL) {
            return ret_internal_error;
        }
    
        if (tolower(choice[0]) != 'y') {
            return ret_success;
        }
    }

    tks_del(tks, No);

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        return ret;
    }

    return ret_success;
}

/* 解析 `tks del` */
enum ret cmd_del(int argc, char* argv[]) {
    enum ret ret = ret_success;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        return ret;
    }

    char* No = NULL;
    bool direct = false;
    char opt;
    while ((opt = getopt(argc, argv, ":n:y")) != -1) {
        switch (opt) {
            case 'n': No = optarg; break;
            case 'y': direct = true; break;
            case '?': {
                printf("Unknown option [%c]\n", optopt);
                cmd_del_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }

            case ':': {
                printf("[-%c] missing argument\n", optopt);
                cmd_del_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }
        }
    }

    if (optind < argc) {
        printf("Unknown argument [%s]\n", argv[optind]);
        cmd_del_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    if (No == NULL) {
        printf("Miss option [-n]\n");
        cmd_del_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    ret = del(&tks, No, direct);
    if (ret != ret_success) {
        goto clean;
    }

clean:
    hm_arr_free(&tks);

    return ret;
}