#include "app.h"

int dispatch(const char *verb, char args[][TOKEN_MAX], int argc, Store *store, History *history,
             char out[][LINE_MAX], int max_lines) {
    if (strcmp(verb, "ADD") == 0) {
        if (argc != 3) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        long long size = 0;
        bool ok_name = valid_label(args[0], MAX_NAME_LEN);
        bool ok_size = parse_uint(args[1], &size);
        bool ok_dir = valid_label(args[2], MAX_DIR_LEN);
        if (!ok_name || !ok_size || !ok_dir) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        op_add(store, history, args[0], size, args[2], out[0]);
        return 1;
    }
    if (strcmp(verb, "UPD") == 0) {
        if (argc != 2) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        long long eid = 0;
        long long size = 0;
        if (!parse_uint(args[0], &eid) || !parse_uint(args[1], &size) || eid < 1) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        op_update(store, history, (int)eid, size, out[0]);
        return 1;
    }
    if (strcmp(verb, "DEL") == 0) {
        if (argc != 1) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        long long eid = 0;
        if (!parse_uint(args[0], &eid) || eid < 1) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        op_delete(store, history, (int)eid, out[0]);
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (argc > 1) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        int count = 1;
        if (argc == 1 && !parse_count(args[0], MAX_UNDO, &count)) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        op_undo(store, history, count, out[0]);
        return 1;
    }
    if (strcmp(verb, "LIST") == 0) {
        if (argc != 2) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        long long floor = 0;
        bool wildcard = strcmp(args[0], "*") == 0;
        if (!wildcard && !valid_label(args[0], MAX_DIR_LEN)) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        if (!parse_uint(args[1], &floor)) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        return list_rows(store, args[0], floor, out, max_lines);
    }
    if (strcmp(verb, "TOP") == 0) {
        if (argc != 1) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        int k = 0;
        if (!parse_count(args[0], MAX_TOP, &k)) {
            strcpy(out[0], "ERR ARG");
            return 1;
        }
        return top_rows(store, k, out, max_lines);
    }
    if (strcmp(verb, "STATS") == 0) {
        if (argc != 0) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        return stats_line(store, out[0]);
    }
    if (strcmp(verb, "DIRS") == 0) {
        if (argc != 0) {
            strcpy(out[0], "ERR SYNTAX");
            return 1;
        }
        return dirs_lines(store, out, max_lines);
    }
    strcpy(out[0], "ERR SYNTAX");
    return 1;
}

int run(FILE *input) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    static char out[CAPACITY + 2][LINE_MAX];
    char raw[1024];
    while (fgets(raw, sizeof(raw), input) != NULL) {
        size_t length = strlen(raw);
        if (length > 0 && raw[length - 1] != '\n' && !feof(input)) {
            int ch = 0;
            while ((ch = fgetc(input)) != '\n' && ch != EOF) {
                continue;
            }
        }
        char verb[TOKEN_MAX];
        char args[TOKEN_MAX_COUNT][TOKEN_MAX];
        int argc = 0;
        if (classify(raw, verb, args, &argc) == 0) {
            continue;
        }
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        int lines = dispatch(verb, args, argc, &store, &history, out, CAPACITY + 2);
        for (int i = 0; i < lines; ++i) {
            printf("%s\n", out[i]);
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run(stdin);
}
