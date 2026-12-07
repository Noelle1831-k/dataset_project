#include "app.h"

static void dispatch(Store *store, const char *command, char **args,
    int argc, char *out, size_t outsz) {
    if (strcmp(command, "SONG") == 0) {
        cmd_song(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_del(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "DETECT") == 0) {
        cmd_detect(store, args, argc, out, outsz);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, args, argc, out, outsz);
        return;
    }
    snprintf(out, outsz, "ERR UNKNOWN_CMD");
}

int main(void) {
    Store store;
    store_init(&store);
    char line[4096];
    char out[8192];
    char command[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        snprintf(command, sizeof(command), "%s", tokens[0]);
        upper_in_place(command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, command, tokens + 1, count - 1, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
