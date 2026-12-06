#include "app.h"

static void dispatch(Store *st, History *hist, char **argv, int argc) {
    const char *cmd = argv[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        cmd_update(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_delete(st, hist, argv + 1, argc - 1);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 1) {
            printf("ERR ARGC\n");
        } else {
            history_undo(hist, st);
        }
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (argc != 3) {
            printf("ERR ARGC\n");
            return;
        }
        if (!is_star(argv[1]) && !is_medium(argv[1])) {
            printf("ERR MEDIUM\n");
            return;
        }
        if (!is_star(argv[2]) && !is_word(argv[2], 32)) {
            printf("ERR CULTURE\n");
            return;
        }
        query_list(st, argv[1], argv[2]);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (argc != 3) {
            printf("ERR ARGC\n");
            return;
        }
        if (!is_star(argv[1]) && !is_medium(argv[1])) {
            printf("ERR MEDIUM\n");
            return;
        }
        int k = 0;
        if (!parse_integer(argv[2], &k) || k < 1 || k > 1000) {
            printf("ERR K\n");
            return;
        }
        ranking_show(st, argv[1], k);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 1) {
            printf("ERR ARGC\n");
            return;
        }
        analytics_stats(st);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store st;
    History hist;
    char line[MAX_LINE];
    store_init(&st);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        char *args[MAX_TOKENS];
        int argc = tokenize_line(line, tokens, MAX_TOKENS);
        for (int i = 0; i < argc; i += 1) {
            args[i] = tokens[i];
        }
        if (argc == 0) {
            continue;
        }
        if (strcmp(args[0], "QUIT") == 0 || strcmp(args[0], "EOF") == 0) {
            if (argc > 1) {
                printf("ERR ARGC\n");
                continue;
            }
            break;
        }
        dispatch(&st, &hist, args, argc);
    }
    return 0;
}
