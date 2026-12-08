#include "../include/uncom.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../../core/include/tks.h"
#include "../../tools/include/ptk.h"
#include "../../tools/include/getnum.h"

#include <hm_arr.h>

#include <string.h>

/* 打印 `uncom` 的帮助信息 */
static void cmd_uncom_help(FILE* out) {
    fprintf(out, "Usage[uncom]: tks uncom [No]\n");
    fprintf(out, "                         No -- the unique number of a task\n");
}

/* 将指定 `序号 No` 任务的状态改成 `未完成` */
static enum ret cmd_uncom_No(hm_arr* tks, const char* arg) {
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

    tk->stat = tk_stat_ing;

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }
    
    ptk(tk);

    return ret_suc;
}

/* 解析 `tks uncom` */
enum ret cmd_uncom(char* argv[]) {
    enum ret ret = ret_suc;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }

    if (argv[1] == NULL) {
        cmd_uncom_help(stderr);
        ret = ret_cmd;
    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_uncom_help(stdout);
    } else {
        ret = cmd_uncom_No(&tks, argv[1]);
    }

    hm_arr_free(&tks);

    return ret;
}