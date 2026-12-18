#include "../include/ls.h"
#include "../../core/include/file.h"
#include "../../core/include/tk.h"
#include "../../tools/include/ptk.h"

#include <hm_map.h>

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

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
    fprintf(out, "Usage[ls]: tks ls [-t <tag> [-a]] [-i]\n");
    fprintf(out, "                  -i -- print basic info when listing tags or tasks\n");
    fprintf(out, "                  [-t <tag>] -- list unfinished tasks of the tag\n");
    fprintf(out, "                  [-a] -- list all tasks (including completed ones) of the tag\n");
}

/* 显示指定标签的所有任务 (包括 `已完成` 和 `未完成`) */
static enum ret cmd_ls_tag(hm_arr* tks, const char* tag, bool show_all, bool show_info) {
    size_t tks_size = hm_arr_size(tks);

    /* Print Ing */
    for (int i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->stat == tk_stat_ing && strcmp(tk->tag, tag) == 0) {
            ptk(tk, show_info);
            printf("\n");
        }
    }

    if (show_all) {
        for (int i = 0; i < tks_size; i++) {
            struct tk* tk = hm_arr_get(tks, i);
            if (tk->stat == tk_stat_com && strcmp(tk->tag, tag) == 0) {
                ptk(tk, show_info);
                printf("\n");
            }
        }
    }
        

    return ret_success;
}   

/* 显示所有标签 */
static enum ret cmd_ls_tags(hm_arr* tks, bool show_info) {
    hm_map map;
    hm_map_init(&map, hash, (hm_cmp)strcmp, NULL, NULL);

    size_t tks_size = hm_arr_size(tks);
    for (int i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        hm_map_ret ret = hm_map_insert(&map, tk->tag, 0);

        /* 重复不算错误 */
        if (ret != hm_map_ret_suc && ret != hm_map_ret_existed) {
            hm_map_free(&map);
            return ret_alloc_failed;
        }

        if (tk->stat == tk_stat_ing) {
            hm_map_entry* e = hm_map_get_entry(&map, tk->tag);
            e->val++;
        }
    }

    hm_map_iter it;
    hm_map_iter_init(&it, &map);

    bool has_tag = false;
    while (hm_map_iter_has_cur(&it)) {
        has_tag = true;
        hm_map_entry e = hm_map_iter_cur(&it);
        const char* tag = e.key;
        
        if (show_info) {
            int ing = (int)e.val;
            printf(COLOR_YELLOW);
            printf("%5d   ", ing);
        }
        
        printf(COLOR_GREEN);
        /* 有空格需要打印引号 */
        if (strchr(tag, ' ') != NULL) {
            printf("\"%s\" ", tag);
        } else {
            printf("%s ", tag);
        }

        if (show_info) {
            printf("\n");
        }

        hm_map_iter_move_next(&it);
    }
    printf(COLOR_RESET);

    if (has_tag && !show_info) {
        printf("\n");
    }
    
    hm_map_free(&map);

    return ret_success;
}

/* 解析 `tks ls` */
enum ret cmd_ls(int argc, char* argv[]) {
    enum ret ret = ret_success;

    hm_arr tks;
    hm_arr_init_dynamic_grow(&tks, 0, (hm_free)tk_free);


    ret = load(&tks, TKS_FILE_DIR);
    if (ret != ret_success) {
        return ret;
    }

    bool tags_show_info = false;
    bool tag_show_info = false;
    bool tag_show_all = false;

    char opt;
    char* tag = NULL;
    while ((opt = getopt(argc, argv, ":iat:")) != -1) {
        switch (opt) {
            case 'i': tag_show_info = true; tags_show_info = true; break;
            case 'a': tag_show_all = true; break;
            case 't': tag = optarg; break;
            case '?': {
                printf("Unknown option [-%c]\n", optopt);
                cmd_ls_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }

            case ':': {
                printf("[-%c] missing argument\n", optopt);
                cmd_ls_help(stderr);
                ret = ret_invalid_command;
                goto clean;
            }
        }
    }

    if (optind < argc) {
        printf("Unknown argument [%s]\n", argv[optind]);
        cmd_ls_help(stderr);
        ret = ret_invalid_command;
        goto clean;
    }

    if (tag != NULL) {
        cmd_ls_tag(&tks, tag, tag_show_all, tag_show_info);
    } else {
        cmd_ls_tags(&tks, tags_show_info);
    }


clean:
    hm_arr_free(&tks);

    return ret;
}