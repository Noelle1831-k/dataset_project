#include "app.h"

static void dispatch(Store *st, int argc, char **argv) {
    if (strcmp(argv[0], "ADD") == 0) {
        cmd_add(st, argc, argv);
    } else if (strcmp(argv[0], "UPD") == 0) {
        cmd_upd(st, argc, argv);
    } else if (strcmp(argv[0], "DEL") == 0) {
        cmd_del(st, argc, argv);
    } else if (strcmp(argv[0], "GEN") == 0) {
        cmd_gen(st, argc, argv);
    } else if (strcmp(argv[0], "SHOW") == 0) {
        cmd_show(st, argc, argv);
    } else if (strcmp(argv[0], "LIST") == 0) {
        cmd_list(st, argc, argv);
    } else if (strcmp(argv[0], "STATS") == 0) {
        cmd_stats(st, argc, argv);
    } else if (strcmp(argv[0], "UNDO") == 0) {
        cmd_undo(st, argc, argv);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    store_init(&store);
    char line[4096];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int argc = split_line(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (argc == 1 && strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, argc, tokens);
    }
    return 0;
}
