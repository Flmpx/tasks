#include "../include/file.h"
#include "../include/tk.h"

#include <flJson.h>
#include <flJsons.h>
#include <hm_map.h>

#include <stdio.h>
#include <string.h>

/* 将JSON中 `tasks` 字段中的一项加载至 `tk` 中 */
static enum ret load_tk(struct tk* tk, flJson* j_tk) {
    
    /* 获取对应字段的JSON节点 */
    flJson* j_title = flJsonObject_Get(j_tk, "title");
    if (j_title == NULL) {
        return ret_de;
    }
    flJson* j_No = flJsonObject_Get(j_tk, "No");
    if (j_No == NULL) {
        return ret_de;
    }
    flJson* j_create_time = flJsonObject_Get(j_tk, "create_time");
    if (j_create_time == NULL) {
        return ret_de;
    }
    flJson* j_content = flJsonObject_Get(j_tk, "content");
    if (j_content == NULL) {
        return ret_de;
    }
    flJson* j_stat = flJsonObject_Get(j_tk, "stat");
    if (j_stat == NULL) {
        return ret_de;
    }
    flJson* j_tag = flJsonObject_Get(j_tk, "tag");
    if (j_tag == NULL) {
        return ret_de;
    }


    /* 将各个字段的JSON节点数据写入 tk 中 */
    const char* title = flJsonString_Get(j_title);
    if (title == NULL) {
        return ret_de;
    }
    if ((tk->title = strdup(title)) == NULL) {
        return ret_mem;
    } 

    long long* No = flJsonLL_Get(j_No);
    if (No == NULL) {
        return ret_de;
    }
    tk->No = *No;

    long long* create_time = flJsonLL_Get(j_create_time);
    if (create_time == NULL) {
        return ret_de;
    }
    tk->create_time = *create_time;

    const char* content = flJsonString_Get(j_content);
    if (content == NULL) {
        return ret_de;
    }
    if ((tk->content = strdup(content)) == NULL) {
        return ret_mem;
    }
    const char* tag = flJsonString_Get(j_tag);
    if (tag == NULL) {
        return ret_de;
    }
    if ((tk->tag = strdup(tag)) == NULL) {
        return ret_mem;
    }
    

    const char* stat = flJsonString_Get(j_stat);
    if (stat == NULL) {
        return ret_de;
    }
    if (strcmp(stat, "ing") == 0) {
        tk->stat = tk_stat_ing;
    } else {
        tk->stat = tk_stat_com;
    }

    if (tk->No > MAX_NO) {
        MAX_NO = tk->No;
    }

    return ret_suc;
}

/* 将文件中的JSON对象全部加载至 `任务数组 tks` 中 */
static enum ret load_obj(hm_arr* tks, flJson* obj) {
    enum ret ret = ret_suc;

    flJson* j_ver = flJsonObject_Get(obj, "version");
    if ( j_ver == NULL ||
        flJsonLL_Get(j_ver) == NULL ||
        *flJsonLL_Get(j_ver) != TKS_JSON_VERSION) {
            return ret_ver;
    }
        
    flJson* j_tks = flJsonObject_Get(obj, "tasks");
    if (j_tks == NULL) {
        return ret_de;
    }

    flJsonArrayIter it;
    flJsonArrayIter_Init(&it, j_tks);

    while (flJsonArrayIter_HasCur(&it)) {
        flJson* j_tk = flJsonArrayIter_Cur(&it);

        struct tk* tk = tk_new();
        if (tk == NULL) {
            return ret_mem;
        }

        ret = load_tk(tk, j_tk);
        if (ret != ret_suc) {
            tk_free(tk);

            return ret;
        }

        if (hm_arr_insert_tail(tks, tk) != hm_arr_ret_suc) {
            tk_free(tk);

            return ret_mem;
        }

        flJsonArrayIter_MoveNext(&it);
    }
    
    return ret;
}

/* 从文件加载数组至 `任务数组 tks` 中  */
enum ret load(hm_arr* tks, const char* filename) {
    enum ret ret = ret_suc;

    FILE* fin = NULL;
    char* json_str = NULL;
    flJson* obj = NULL;
    
    fin = fopen(filename, "r");
    if (fin == NULL) {
        ret = ret_in;
        goto clean;
    }
    
    if (fseek(fin, 0, SEEK_END) == -1) {
        ret = ret_in;
        goto clean;
    }
    size_t json_str_size = ftell(fin);
    if (json_str_size == -1) {
        ret = ret_in;
        goto clean;
    }
    if (fseek(fin, 0, SEEK_SET) == -1) {
        ret = ret_in;
        goto clean;
    }


    json_str = malloc(json_str_size + 1);
    if (json_str == NULL) {
        ret = ret_mem;
        goto clean;
    }

    if (fread(json_str, sizeof(char), json_str_size, fin) != json_str_size) {
        ret = ret_in;
        goto clean;
    }

    json_str[json_str_size] = '\0';

    obj = flJson_Parse(json_str);
    if (obj == NULL) {
        ret = ret_de;
        goto clean;
    }

    ret = load_obj(tks, obj);
    if (ret != ret_suc) {
        goto clean;
    }


    clean:
        if (fin != NULL) fclose(fin);
        if (json_str != NULL) free(json_str);
        if (obj != NULL) flJson_UnRef(obj); 
    
    return ret;
}


/* 将 `tk` 中的内容加载至JSON中 `tasks` 字段中的一项 */
static enum ret save_tk(flJson* j_tk, struct tk* tk) {
    if (flJsonObject_AddS(j_tk, "title", tk->title) != flRet_Suc) {
        return ret_mem;
    }
    
    if (flJsonObject_AddL(j_tk, "No", tk->No) != flRet_Suc) {
        return ret_mem;
    }
    
    if (flJsonObject_AddL(j_tk, "create_time", tk->create_time) != flRet_Suc) {
        return ret_mem;
    }
    
    if (flJsonObject_AddS(j_tk, "content", tk->content) != flRet_Suc) {
        return ret_mem;
    }
    if (flJsonObject_AddS(j_tk, "tag", tk->tag) != flRet_Suc) {
        return ret_mem;
    }
    
    const char* stat = tk->stat == tk_stat_ing ? "ing" : "com";
    
    if (flJsonObject_AddS(j_tk, "stat", stat) != flRet_Suc) {
        return ret_mem;
    }

    return ret_suc;
}


/*将 `任务数组 tks` 加载至文件中的JSON对象 (包括文件版本信息) */
static enum ret save_obj(flJson* obj, hm_arr* tks) {
    enum ret ret = ret_suc;

    if (flJsonObject_AddL(obj, "version", TKS_JSON_VERSION) != flRet_Suc) {
        return ret_mem;
    } 

    flJson* j_tks = flJsonArray_New();
    if (j_tks == NULL) {
        return ret_mem;
    }

    size_t tks_size = hm_arr_size(tks);
    for (size_t i = 0; i < tks_size; i++) {
        flJson* j_tk = flJsonObject_New();
        if (j_tk == NULL) {
            flJson_UnRef(j_tks);
            return ret_mem;
        }

        struct tk* tk = hm_arr_get(tks, i);

        ret = save_tk(j_tk, tk);
        if (ret != ret_suc) {
            flJson_UnRef(j_tks);
            flJson_UnRef(j_tk);
            
            return ret;
        }
        
        if (flJsonArray_Add(j_tks, j_tk, i) != flRet_Suc) {
            flJson_UnRef(j_tks);
            flJson_UnRef(j_tk);

            return ret_mem;
        }

        flJson_UnRef(j_tk);
    }

    if (flJsonObject_Add(obj, "tasks", j_tks) != flRet_Suc) {
        flJson_UnRef(j_tks);
        
        return ret_mem;
    }
    
    flJson_UnRef(j_tks);

    return ret_suc;
}



/* `任务数组 tks` 写入文件 */
enum ret save(hm_arr* tks, const char* filename) {
    enum ret ret = ret_suc;

    FILE* fout = NULL;
    char* json_str = NULL;
    flJson* obj = NULL;

    obj = flJsonObject_New();
    if (obj == NULL) {
        ret = ret_mem;
        goto clean;
    }

    ret = save_obj(obj, tks);
    if (ret != ret_suc) {
        goto clean;
    }

    json_str = flJson_Dump(obj);
    if (json_str == NULL) {
        ret = ret_mem;
        goto clean;
    }

    fout = fopen(filename, "w");
    if (fout == NULL) {
        ret = ret_in;
        goto clean;
    }
    
    size_t json_str_l = strlen(json_str);
    
    if (fwrite(json_str, sizeof(char), json_str_l, fout) != json_str_l) {
        ret = ret_in;
        goto clean;
    }

    clean:
        if (fout != NULL) fclose(fout);
        if (json_str != NULL) free(json_str);
        if (obj != NULL) flJson_UnRef(obj);

    return ret;
}
