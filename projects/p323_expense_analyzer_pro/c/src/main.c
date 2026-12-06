#include "app.h"

#include <stddef.h>

static void dispatch(Store *store, const char *command, int argc, char *argv[]) {
    if (strcmp(command, "ADD") == 0) {
        printf("%s\n", cmd_add(store, argc, argv));
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        printf("%s\n", cmd_update(store, argc, argv));
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        printf("%s\n", cmd_del(store, argc, argv));
        return;
    }
    if (strcmp(command, "BUDGET") == 0) {
        printf("%s\n", cmd_budget(store, argc, argv));
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        cmd_list(store, argc, argv);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, argc, argv);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (argc != 0) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        cmd_report(store);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        printf("%s\n", cmd_undo(store, argc, argv));
        return;
    }
    printf("ERR UNKNOWN %s\n", command);
}

int main(void) {
    static Store store;
    char line[1024];
    store_init(&store);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char command[16];
        char *tokens[8];
        int count = tokenize_line(line, tokens, 8);
        if (count == 0) {
            continue;
        }
        copy_upper(command, tokens[0], sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, command, count - 1, tokens + 1);
    }
    return 0;
}
