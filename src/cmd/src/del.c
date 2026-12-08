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

/* 打印 `del` 的帮助信息 */
static void cmd_del_help(FILE* out) {
    fprintf(out, "Usage[del]: tks del [No]\n");
    fprintf(out, "                     No -- the unique number of a task\n");
}

/* 将指定 `序号 No` 的任务删除 */
static enum ret cmd_del_No(hm_arr* tks, const char* arg) {
    enum ret ret = ret_suc;
    
    int No = -1;
    ret = get_int(arg, &No);
    if (ret != ret_suc) {
        if (ret == ret_nrange) {
            printf("`%s` is overflow\n", arg);
        } else if (ret == ret_ernum) {
            printf("`%s` is not a number\n", arg);
        }
        return ret;
    }

    struct tk* tk = tks_get(tks, No);
    if (tk == NULL) {
        return ret_nono;
    }

    ptk(tk);

    printf("Delete it? (y/n) ---- ");

    char buf[4] = "no";
    if (fgets(buf, 3, stdin) == NULL) {
        return ret_in;
    }

    if (tolower(buf[0]) != 'y') {
        return ret_suc;
    }

    tks_del(tks, No);

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }

    return ret_suc;
}

/* 解析 `tks del` */
enum ret cmd_del(char* argv[]) {
    enum ret ret = ret_suc;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }

    if (argv[1] == NULL) {
        cmd_del_help(stderr);
        ret = ret_cmd;
    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_del_help(stdout);
    } else {
        ret = cmd_del_No(&tks, argv[1]);
    }

    hm_arr_free(&tks);

    return ret;
}