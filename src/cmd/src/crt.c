#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../include/crt.h"

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* 打印 `crt` 命令的帮助信息 */
static void cmd_crt_help(FILE* out) {
    fprintf(out, "Usage[crt]: tks crt [-t <tag>] [-c <content>]\n");
    fprintf(out, "                    [-t <tag>] -- the tag of the new task\n");
    fprintf(out, "                    [-c <content>] -- the content of the new task\n");
}

/* 构建 `tk` 并插入 `tks` */
static enum ret insert(hm_arr* tks, const char* tag, const char* content) {
    struct tk* tk = tk_new();
    if (tk == NULL) {
        return ret_alloc_failed;
    }

    if ((tk->tag = strdup(tag)) == NULL) {
        tk_free(tk);
        return ret_alloc_failed;
    }

    if ((tk->content = strdup(content)) == NULL) {
        tk_free(tk);
        return ret_alloc_failed;
    }

    tk->create_time = time(NULL);
    tk->No = ++MAX_NO;
    tk->stat = tk_stat_ing;

    if (hm_arr_insert_head(tks, tk) != hm_arr_ret_suc) {
        tk_free(tk);
        return ret_alloc_failed;
    }

    enum ret ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        tk_free(tk);
        return ret;
    }

    return ret_success;
}

/* 删除字符串中的换行符 */
static void del_breakline(char* s) {
    while (*s != '\0') {
        if (*s == '\n' || *s == '\r') {
            *s = ' ';
        }
        s++;
    }
}

/* 解析 `tks crt` */
enum ret cmd_crt(int argc, char* argv[]) {
    enum ret ret = ret_success;
    
    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);

    if (ret != ret_success) {
        return ret;
    }
    
    char* tag = "default";
    char* content = NULL;

    char opt;
    while ((opt = getopt(argc, argv, ":t:c:")) != -1) {
        switch (opt) {
            case 't': tag = optarg; break;
            case 'c': content = optarg; break;
            case '?': {
                printf("Unknown option [-%c]\n", optopt);
                cmd_crt_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }

            case ':': {
                printf("[-%c] missing argument\n", optopt);
                cmd_crt_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }
        }
    }

    if (optind < argc) {
        printf("Unknown argument [%s]\n", argv[optind]);
        cmd_crt_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    if (content == NULL) {
        printf("Miss option [-c]\n");
        cmd_crt_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    if (optind < argc) {
        printf("Unknown argument [%s]\n", argv[optind]);
        cmd_crt_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }


    /* tag 中不允许出现换行 */
    del_breakline(tag);

    ret = insert(&tks, tag, content);
    if (ret != ret_success) {
        goto clean;
    }

clean:
    hm_arr_free(&tks);

    return ret;
}