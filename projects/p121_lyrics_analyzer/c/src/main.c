#include "app.h"

void out_err(const char *code) {
    printf("ERR %s\n", code);
}

int main(void) {
    char raw[LINE_CAP];
    char *fields[MAX_FIELDS];
    Store store;
    History history;
    store.count = 0;
    history.depth = 0;
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        int argc = split_fields(raw, fields, MAX_FIELDS);
        if (argc == 0) {
            continue;
        }
        if (strcmp(fields[0], "QUIT") == 0 || strcmp(fields[0], "EOF") == 0) {
            break;
        }
        if (strcmp(fields[0], "LOAD") == 0) {
            do_load(&store, &history, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "APPEND") == 0) {
            do_append(&store, &history, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "UPDATE") == 0) {
            do_update(&store, &history, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "DELETE") == 0) {
            do_delete(&store, &history, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "UNDO") == 0) {
            do_undo(&store, &history, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "LIST") == 0) {
            do_list(&store, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "STATS") == 0) {
            do_stats(&store, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "TOP") == 0) {
            do_top(&store, fields + 1, argc - 1);
        } else if (strcmp(fields[0], "RANK") == 0) {
            do_rank(&store, fields + 1, argc - 1);
        } else {
            out_err("CMD");
        }
    }
    return 0;
}
