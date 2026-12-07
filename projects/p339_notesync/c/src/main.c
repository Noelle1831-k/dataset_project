#include "app.h"

static void dispatch(State *st, History *hist, char **argv, int argc) {
    if (strcmp(argv[0], "CREATE") == 0) {
        cmd_create(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "EDIT") == 0) {
        cmd_edit(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "TAG") == 0) {
        cmd_tag(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "DEL") == 0) {
        cmd_del(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "SYNC") == 0) {
        cmd_sync(st, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "HIST") == 0) {
        cmd_hist(st, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "RESTORE") == 0) {
        cmd_restore(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "UNDO") == 0) {
        cmd_undo(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "RANK") == 0) {
        cmd_rank(st, argv + 1, argc - 1);
        return;
    }
    if (strcmp(argv[0], "STATS") == 0) {
        cmd_stats(st, argv + 1, argc - 1);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static State st;
    History hist;
    char line[4096];
    if (!history_init(&hist)) {
        return 1;
    }
    state_init(&st);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        char *argv[MAX_ARGS];
        int argc = tokenize(line, argv, MAX_ARGS);
        if (argc == 0) {
            continue;
        }
        upper_text(argv[0]);
        if (strcmp(argv[0], "QUIT") == 0) {
            break;
        }
        dispatch(&st, &hist, argv, argc);
    }
    history_free(&hist);
    return 0;
}
