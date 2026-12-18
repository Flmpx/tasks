#include "../include/tks.h"


/**
 * 通过 `序号 No` 获取 `任务数组 tks` 中的任务指针
 * 
 * @return - 若不存在, 则返回 `NULL`
 */
struct tk* tks_get(hm_arr* tks, int No) {
    size_t tks_size = hm_arr_size(tks);
    for (size_t i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->No == No) {
            return tk;
        }
    }

    return NULL;
}

/**
 * 通过 `序号 No` 删除 `任务数组 tks` 中的任务
 * 
 * @return - 若不存在, 则返回 `ret_task_not_found`
 */
enum ret tks_del(hm_arr* tks, int No) {
    size_t tks_size = hm_arr_size(tks);
    for (size_t i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->No == No) {
            hm_arr_del(tks, i);

            return ret_success;
        }
    }

    return ret_task_not_found;
}

/**
 * 通过 `序号 No` 弹出 `任务数组 tks` 中的任务
 * 
 * @note - 返回的 `tk` 需要手动释放
 * 
 * @return - 若不存在, 则返回 `NULL`
 */
struct tk* tks_pop(hm_arr* tks, int No) {
    size_t tks_size = hm_arr_size(tks);
    for (size_t i = 0; i < tks_size; i++) {
        struct tk* tk = hm_arr_get(tks, i);
        if (tk->No == No) {
            return hm_arr_pop(tks, i);
        }
    }

    return NULL;
}