#include "cmd/include/ls.h"
#include "cmd/include/complete.h"
#include "cmd/include/create.h"
#include "cmd/include/del.h"
#include "cmd/include/uncomplete.h"
#include "cmd/include/init.h"
#include "core/include/error.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


void cmd_help(FILE* out) {
    fprintf(out, "Usage: tks [ls|del|init|create|complete|complete]\n");
    fprintf(out, "            ls -- list all tags or tasks\n");
    fprintf(out, "            del -- del a task\n");
    fprintf(out, "            init -- initial the data\n");
    fprintf(out, "            create -- create a task\n");
    fprintf(out, "            complete -- change a task's status to `complete`\n");
    fprintf(out, "            uncomplete -- change a task's status to `ing`\n");
}

int main(int argc, char* argv[]) {
    enum ret ret = ret_suc;

    if (argv[1] == NULL) {
        cmd_help(stderr);
        exit(EXIT_FAILURE);
    } else if (strcmp(argv[1], "ls") == 0) {
        ret = cmd_ls(argv + 1);

    } else if (strcmp(argv[1], "del") == 0) {
        ret = cmd_del(argv + 1);

    } else if (strcmp(argv[1], "create") == 0) {
        ret = cmd_create(argv + 1);

    } else if (strcmp(argv[1], "complete") == 0) {
        ret = cmd_complete(argv + 1);

    } else if (strcmp(argv[1], "uncomplete") == 0) {
        ret = cmd_uncomplete(argv + 1);

    } else if (strcmp(argv[1], "init") == 0) {
        ret = cmd_init();

    } else if (strcmp(argv[1], "--help") == 0) {
        cmd_help(stdout);
        exit(EXIT_SUCCESS);
    } else {
        fprintf(stderr, "Unknown command --- %s\n", argv[1]);
        cmd_help(stderr);
        exit(EXIT_FAILURE);
    }

    if (ret != ret_suc) {
        fprintf(stderr, COLOR_RED "Error Generate ---------- %s" COLOR_RESET "\n", get_error_s(ret));
        exit(EXIT_FAILURE);
    }

    return 0;
}