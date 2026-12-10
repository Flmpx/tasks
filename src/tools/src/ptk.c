#include "../include/ptk.h"

#include <stdio.h>

void ptk(struct tk* tk, bool show_info) {
    const char* token = "○";
    if (tk->stat == tk_stat_ing) {
        token = "○";
    } else {
        token = "●";
    }

    if (show_info) {
        struct tm time = *localtime(&(tk->create_time));
    
        printf("%s %04d-%02d-%02d %02d:%02d:%02d %s %d %s %s %s\n", token,
                                                        time.tm_year + 1900, 
                                                        time.tm_mon,
                                                        time.tm_mday,
                                                        time.tm_hour, 
                                                        time.tm_min,
                                                        time.tm_sec,
                                                        token, tk->No, token, tk->tag, token);
    }
    const int p_cnt = 3;
    for (int i = 0; i < p_cnt; i++) {
        printf("%s", token);
    }
    printf("\n%s\n", tk->content);
}