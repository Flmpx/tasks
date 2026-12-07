#include "../include/ls.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"

#include <hm_set.h>

#include <stdlib.h>
#include <string.h>
#include <time.h>

static const size_t mod = 1000000009;
static const size_t base = 131;

/* Hash 字符串 */
static size_t hash(const void* ptr) {
    char* key = (char*)ptr;
    size_t hash_res = 0;
    for (size_t i = 0; key[i]; i++) {
        hash_res = (hash_res * base + key[i] + 199) % mod;
    }
    return hash_res;
}

/* 打印 `ls` 的帮助信息 */
static void cmd_ls_help(FILE* out) {
    fprintf(out, "Usage[ls]: tks ls [tag|{null}]\n");
    fprintf(out, "                   tag -- list all tasks of this tag\n");
    fprintf(out, "                   {null} -- list all tags\n");
}

/* 显示指定标签的所有任务 (包括 `已完成` 和 `未完成`) */
static enum ret cmd_ls_tag(hm_arr* tks, const char* tag) {
   size_t tks_size = hm_arr_size(tks);

   /* Print Ing */
   for (int i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->stat == tk_stat_ing && strcmp(tk->tag, tag) == 0) {
            struct tm time = *localtime(&(tk->create_time));

            printf("○ %04d-%02d-%02d %02d:%02d:%02d ○ %d ○\n", time.tm_year + 1900, 
                                                         time.tm_mon,
                                                         time.tm_mday,
                                                         time.tm_hour, 
                                                         time.tm_min,
                                                         time.tm_sec,
                                                         tk->No);

            printf("○ %s ○\n", tk->title);
            
            printf("%s\n\n", tk->content);
        }
   }

   for (int i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->stat == tk_stat_com && strcmp(tk->tag, tag) == 0) {
            struct tm time = *localtime(&(tk->create_time));

            printf("● %04d-%02d-%02d %d:%d:%d ● %d ●\n", time.tm_year + 1900, 
                                                         time.tm_mon,
                                                         time.tm_mday,
                                                         time.tm_hour, 
                                                         time.tm_min,
                                                         time.tm_sec,
                                                         tk->No);

            printf("● %s ●\n", tk->title);
            
            printf("%s\n\n", tk->content);
        }
   }

   return ret_suc;
}   

/* 显示所有标签 */
static enum ret cmd_ls_tags(hm_arr* tks) {
    hm_set set;
    hm_set_init(&set, hash, (hm_cmp)strcmp, NULL);

    size_t tks_size = hm_arr_size(tks);
    for (int i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        hm_set_ret ret = hm_set_insert(&set, tk->tag);

        /* 重复不算错误 */
        if (ret != hm_set_ret_suc && ret != hm_set_ret_existed) {
            hm_set_free(&set);

            return ret_mem;
        }
    }

    hm_set_iter it;
    hm_set_iter_init(&it, &set);

    printf(COLOR_GREEN);
    bool has_tag = false;
    while (hm_set_iter_has_cur(&it)) {
        has_tag = true;
        const char* tag = hm_set_iter_cur(&it).key;

        /* 有空格需要打印引号 */
        if (strchr(tag, ' ') != NULL) {
            printf("\"%s\" ", tag);
        } else {
            printf("%s ", tag);
        }

        hm_set_iter_move_next(&it);
    }
    printf(COLOR_RESET);
    if (has_tag) {
        printf("\n");
    }
    

    hm_set_free(&set);

    return ret_suc;
}

/* 解析 `tks ls` */
enum ret cmd_ls(char* argv[]) {
    enum ret ret = ret_suc;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);


    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_suc) {
        return ret;
    }

    if (argv[1] == NULL) {
        ret = cmd_ls_tags(&tks);
    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_ls_help(stdout);
    } else {
        ret = cmd_ls_tag(&tks, argv[1]);
    }

    hm_arr_free(&tks);

    return ret;
}