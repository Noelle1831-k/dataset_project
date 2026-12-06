#include "app.h"

static void dispatch(const ParsedLine *line, Store *store) {
    if (strcmp(line->command, "LOAD") == 0) {
        if (line->argc != 4) {
            printf("ERR ARGS\n");
            return;
        }
        long long values[3];
        if (!parse_args_ints(line, 1, 3, values)) {
            printf("ERR INT\n");
            return;
        }
        command_load(store, line->args[0], values[0], values[1], values[2]);
        return;
    }
    if (strcmp(line->command, "SET") == 0) {
        if (line->argc != 4) {
            printf("ERR ARGS\n");
            return;
        }
        long long values[3];
        if (!parse_args_ints(line, 1, 3, values)) {
            printf("ERR INT\n");
            return;
        }
        command_set(store, line->args[0], values[0], values[1], values[2]);
        return;
    }
    if (strcmp(line->command, "ENHANCE") == 0) {
        if (line->argc != 3) {
            printf("ERR ARGS\n");
            return;
        }
        long long values[2];
        if (!parse_args_ints(line, 1, 2, values)) {
            printf("ERR INT\n");
            return;
        }
        command_enhance(store, line->args[0], values[0], values[1]);
        return;
    }
    if (strcmp(line->command, "UNDO") == 0) {
        if (line->argc != 1) {
            printf("ERR ARGS\n");
            return;
        }
        command_undo(store, line->args[0]);
        return;
    }
    if (strcmp(line->command, "SCAN") == 0) {
        if (line->argc != 3) {
            printf("ERR ARGS\n");
            return;
        }
        long long values[2];
        if (!parse_args_ints(line, 1, 2, values)) {
            printf("ERR INT\n");
            return;
        }
        command_scan(store, line->args[0], values[0], values[1]);
        return;
    }
    if (strcmp(line->command, "STATS") == 0) {
        if (line->argc != 1) {
            printf("ERR ARGS\n");
            return;
        }
        command_stats(store, line->args[0]);
        return;
    }
    if (strcmp(line->command, "RANK") == 0) {
        if (line->argc != 1) {
            printf("ERR ARGS\n");
            return;
        }
        long long value = 0;
        if (!parse_args_ints(line, 0, 1, &value)) {
            printf("ERR INT\n");
            return;
        }
        command_rank(store, value);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Store store;
    store_init(&store);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        if (!parse_line(line, &parsed)) {
            continue;
        }
        if (strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        dispatch(&parsed, &store);
    }
    return 0;
}
