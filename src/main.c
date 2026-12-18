#include "cmd/include/ls.h"
#include "cmd/include/com.h"
#include "cmd/include/crt.h"
#include "cmd/include/del.h"
#include "cmd/include/uncom.h"
#include "cmd/include/init.h"
#include "core/include/error.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


void cmd_help(FILE* out) {
    fprintf(out, "Usage: tks [ls|del|init|crt|com|uncom]\n");
    fprintf(out, "            init -- initialize the data\n");
    fprintf(out, "            ls -- list all tags or tasks\n");
    fprintf(out, "            crt -- create a task\n");
    fprintf(out, "            com -- change a task's status to `complete`\n");
    fprintf(out, "            uncom -- change a task's status to `ing`\n");
    fprintf(out, "            del -- delete a task\n");
}

int main(int argc, char* argv[]) {
    enum ret ret = ret_success;

    if (argv[1] == NULL) {
        cmd_help(stderr);
        exit(EXIT_FAILURE);
    } else if (strcmp(argv[1], "ls") == 0) {
        ret = cmd_ls(argc - 1, argv + 1);

    } else if (strcmp(argv[1], "del") == 0) {
        ret = cmd_del(argc - 1, argv + 1);

    } else if (strcmp(argv[1], "crt") == 0) {
        ret = cmd_crt(argc - 1, argv + 1);

    } else if (strcmp(argv[1], "com") == 0) {
        ret = cmd_com(argc - 1, argv + 1);

    } else if (strcmp(argv[1], "uncom") == 0) {
        ret = cmd_uncom(argc - 1, argv + 1);

    } else if (strcmp(argv[1], "init") == 0) {
        ret = cmd_init();

    } else {
        fprintf(stderr, "Unknown command [%s]\n", argv[1]);
        cmd_help(stderr);
        exit(EXIT_FAILURE);
    }

    if (ret != ret_success) {
        fprintf(stderr, COLOR_RED "Error: %s" COLOR_RESET "\n", get_error_s(ret));
        exit(EXIT_FAILURE);
    } else {
        exit(EXIT_SUCCESS);
    }
}