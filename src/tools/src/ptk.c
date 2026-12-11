#include "../include/ptk.h"

#include <stdio.h>

void ptk(struct tk* tk, bool show_info) {

    bool com = tk->stat == tk_stat_ing ? false : true;

    
    if (show_info) {
        const char* token = com ? "●" : "○";

        struct tm time = *localtime(&(tk->create_time));
    
        printf(COLOR_DIM);
        printf("%s %04d-%02d-%02d %02d:%02d:%02d %s %d %s %s %s\n", token,
                                                        time.tm_year + 1900, 
                                                        time.tm_mon,
                                                        time.tm_mday,
                                                        time.tm_hour, 
                                                        time.tm_min,
                                                        time.tm_sec,
                                                        token, tk->No, token, tk->tag, token);
        printf(COLOR_RESET);
    }
    

    printf(COLOR_DIM "%s " COLOR_RESET, com ? "☑" : "☐");
    printf("%s\n", tk->content);
}