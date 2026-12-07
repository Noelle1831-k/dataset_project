#include "app.h"

static void analyze_command(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 != 1) {
        printf("ERR ARG\n");
        return;
    }
    const char *target = tokens[1];
    if (strcmp(target, "ALL") == 0) {
        analyze_all(store);
        return;
    }
    if (!valid_id(target)) {
        printf("ERR ID\n");
        return;
    }
    Track *track = store_get(store, target);
    if (track == NULL) {
        printf("ERR ID\n");
        return;
    }
    analyze_track(track);
}

void dispatch_line(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    const char *command = tokens[0];
    if (strcmp(command, "LOAD") == 0) {
        cmd_load(store, hist, tokens, count);
        return;
    }
    if (strcmp(command, "APPEND") == 0) {
        cmd_append(store, hist, tokens, count);
        return;
    }
    if (strcmp(command, "SET") == 0) {
        cmd_set(store, hist, tokens, count);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_del(store, hist, tokens, count);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, hist, tokens, count);
        return;
    }
    if (strcmp(command, "ANALYZE") == 0) {
        analyze_command(store, tokens, count);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, tokens, count);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store store;
    History hist;
    memset(&store, 0, sizeof(Store));
    memset(&hist, 0, sizeof(History));
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_COUNT][TOKEN_MAX];
        int count = tokenize_line(line, tokens, TOKEN_COUNT);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch_line(&store, &hist, tokens, count);
    }
    return 0;
}
