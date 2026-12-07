#ifndef TKS_CORE_TK_H
#define TKS_CORE_TK_H

#include "../../config.h"

#include <time.h>

/* 任务的状态 */
enum tk_stat {
    tk_stat_ing,    // 未完成 或 正在进行
    tk_stat_com,    // 已完成
};



/* 任务中的最大序号 */
extern int MAX_NO;

/* 任务 */
struct tk {
    char* content;          // 内容
    char* title;            // 任务标题
    char* tag;              // 标签
    time_t create_time;     // 创建时间
    int No;                 // 序号, 必须唯一
    enum tk_stat stat;      // 任务状态
};



struct tk* tk_new();
void tk_free(struct tk* tk);


#endif