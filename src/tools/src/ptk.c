#include "../include/ptk.h"

#include <stdio.h>

void ptk(struct tk* tk) {
    struct tm time = *localtime(&(tk->create_time));

    const char* token = "○";
    if (tk->stat == tk_stat_ing) {
        token = "○";
    } else {
        token = "●";
    }

    printf("%s %04d-%02d-%02d %d:%d:%d %s %d %s %s %s\n", token,
                                                    time.tm_year + 1900, 
                                                    time.tm_mon,
                                                    time.tm_mday,
                                                    time.tm_hour, 
                                                    time.tm_min,
                                                    time.tm_sec,
                                                    token, tk->No, token, tk->tag, token);

    printf("%s %s %s\n", token, tk->title, token);
    
    printf("%s\n", tk->content);
}