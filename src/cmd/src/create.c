#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../include/create.h"

#include <hm_str.h>

#include <stdlib.h>
#include <string.h>

/* 打印create命令的帮助信息 */
static void cmd_create_help(FILE* out) {
    fprintf(out, "Usage[create]: tks create [tag] [title|{null}] [content|{null}]\n");
    fprintf(out, "                           tag -- the tag of new task\n");
    fprintf(out, "                           title -- the title of new task\n");
    fprintf(out, "                           content -- the content of new task\n");
}

/**
 * 获取输入以指定字符为结束位置的字符串
 * 
 * @note - 返回字符串为动态分配, 需使用 `free()` 进行释放
 * 
 * @return - 异常返回 `NULL`
 */
static char* get_s(char stop) {
    hm_str str;
    if (hm_str_init(&str) != hm_str_ret_suc) {
        return NULL;
    }

    char ch;
    while ((ch = getchar()) != stop) {
        if (hm_str_append_ch(&str, ch) != hm_str_ret_suc) {
            hm_str_free(&str);
            return NULL;
        }
    }
    
    return hm_str_pop(&str);
}

/* 根据命令行内容或者输入的内容将新任务添加至 `任务数组 tks` */
static enum ret cmd_create_tag(hm_arr* tks, char* argv[]) {
    enum ret ret = ret_suc;

    struct tk* tk = tk_new();
    if (tk == NULL) {
        return ret_mem;
    }

    const char* tag = argv[0];
    if ((tk->tag = strdup(tag)) == NULL) {
        tk_free(tk);
        return ret_mem;
    }

    if (argv[1] != NULL) {
        const char* title = argv[1];
        if ((tk->title = strdup(title)) == NULL) {
            tk_free(tk);
            return ret_mem;
        }
        
        if (argv[2] != NULL) {
            const char* content = argv[2];
            if ((tk->content = strdup(content)) == NULL) {
                tk_free(tk);
                return ret_mem;
            }
            
        } else {
            printf("Enter Tag: ");
            if ((tk->content = get_s('\n')) == NULL) {
                tk_free(tk);
                return ret_mem;
            }
        }
    } else {
        printf("Enter  Tiltle: ");
        if ((tk->title = get_s('\n')) == NULL) {
            tk_free(tk);
            return ret_mem;
        }
        
        printf("Enter Content: ");
        if ((tk->content = get_s('\n')) == NULL) {
            tk_free(tk);
            return ret_mem;
        }
    }

    tk->No = ++MAX_NO;
    tk->stat = tk_stat_ing;
    tk->create_time = time(NULL);

    if (hm_arr_insert_head(tks, tk) != hm_arr_ret_suc) {
        tk_free(tk);
    }

    ret = save(tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        tk_free(tk);
        return ret;
    }

    return ret_suc;
}

/* 解析 `tks create` */
enum ret cmd_create(char* argv[]) {
    enum ret ret = ret_suc;
    
    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);

    ret = load(&tks, TKS_FILE_DIR);

    if (ret != ret_suc) {
        return ret;
    }

    if (argv[1] == NULL) {
        cmd_create_help(stderr);
        ret = ret_cmd;
    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_create_help(stdout);
    } else {
        ret = cmd_create_tag(&tks, argv + 1);
    }

    hm_arr_free(&tks);

    return ret;
}