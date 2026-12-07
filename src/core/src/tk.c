#include "../include/tk.h"

#include <stdlib.h>

int MAX_NO = 0;

/**
 * 创建新的任务 tk
 * 
 * @note - tk 的 `No` `create_time` 为 0, `content` `title` `tag` 字段为空指针, `stat` 字段为 `tk_stat_ing`, 故需要手动修改
 */
struct tk* tk_new() {
    struct tk* tk = malloc(sizeof(struct tk));
    if (tk == NULL) {
        return NULL;
    }

    tk->content = tk->title = tk->tag = NULL;
    tk->create_time = tk->No = 0;
    tk->stat = tk_stat_ing;

    return tk;
}

/**
 * 释放掉任务 tk
 */
void tk_free(struct tk* tk) {
    if (tk == NULL) {
        return;
    }
    
    free(tk->title);
    free(tk->content);
    free(tk->tag);
    free(tk);
}