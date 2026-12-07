#include "app.h"

void dispatch(Store *store, char tokens[][TOKEN_MAX], int count) {
    const char *command = tokens[0];
    char (*args)[TOKEN_MAX] = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, args, argc);
        return;
    }
    if (strcmp(command, "UPD") == 0) {
        cmd_update(store, args, argc);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_delete(store, args, argc);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, args, argc);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        cmd_list(store, args, argc);
        return;
    }
    if (strcmp(command, "PLAN") == 0) {
        cmd_plan(store, args, argc);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, args, argc);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, args, argc);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    store_init(&store);
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, tokens, count);
    }
    store_free(&store);
    return 0;
}
