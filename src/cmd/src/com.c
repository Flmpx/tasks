#include "../include/com.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../../core/include/tks.h"
#include "../../tools/include/ptk.h"
#include "../../tools/include/getnum.h"

#include <hm_arr.h>

#include <string.h>

/* 打印 `com` 的帮助信息 */
static void cmd_com_help(FILE* out) {
    fprintf(out, "Usage[com]: tks com [No]\n");
    fprintf(out, "                     No -- the unique number of a task\n");
}

/* 将指定 `序号 No` 任务的状态改成 `已完成` */
static enum ret cmd_com_No(hm_arr* tks, const char* arg) {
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

    tk->stat = tk_stat_com;

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }
    
    ptk(tk);

    return ret_suc;
}

/* 解析 `tks com` */
enum ret cmd_com(char* argv[]) {
    enum ret ret = ret_suc;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }

    if (argv[1] == NULL) {
        cmd_com_help(stderr);
        ret = ret_cmd;
    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_com_help(stdout);
    } else {
        ret = cmd_com_No(&tks, argv[1]);
    }

    hm_arr_free(&tks);

    return ret;
}