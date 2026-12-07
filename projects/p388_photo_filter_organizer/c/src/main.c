#include "app.h"

static void print_error(int code) {
    printf("%s\n", result_error(code));
}

static int dispatch(char **tokens, int argc, Store *store, History *history) {
    const char *command = tokens[0];
    char **args = &tokens[1];
    int count = argc - 1;
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0) {
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        int code = add_command(store, history, count, args);
        if (code != RES_OK) {
            print_error(code);
            return 0;
        }
        int fid = 0;
        parse_int_strict(args[0], &fid);
        printf("OK ADD %d\n", fid);
    } else if (strcmp(command, "UPDATE") == 0) {
        int code = update_command(store, history, count, args);
        if (code != RES_OK) {
            print_error(code);
            return 0;
        }
        int fid = 0;
        parse_int_strict(args[0], &fid);
        printf("OK UPDATE %d %s\n", fid, args[1]);
    } else if (strcmp(command, "DELETE") == 0) {
        int code = delete_command(store, history, count, args);
        if (code != RES_OK) {
            print_error(code);
            return 0;
        }
        int fid = 0;
        parse_int_strict(args[0], &fid);
        printf("OK DELETE %d\n", fid);
    } else if (strcmp(command, "GET") == 0) {
        if (count != 1) {
            printf("ERR ARGS\n");
        } else {
            int fid = 0;
            if (!parse_int_strict(args[0], &fid)) {
                printf("ERR NUM\n");
            } else if (!within_range(fid, 1, 1000000000)) {
                printf("ERR RANGE\n");
            } else if (!query_get(store, fid)) {
                printf("ERR NOT_FOUND\n");
            }
        }
    } else if (strcmp(command, "LIST") == 0) {
        if (count != 4) {
            printf("ERR ARGS\n");
        } else if (strcmp(args[0], "*") != 0 &&
                   !valid_token(args[0], MAX_CATEGORY_LEN)) {
            printf("ERR TOKEN\n");
        } else if (strcmp(args[1], "*") != 0 && !valid_tag(args[1])) {
            printf("ERR TOKEN\n");
        } else {
            int low = 0;
            int high = 0;
            if (!parse_int_strict(args[2], &low) ||
                !parse_int_strict(args[3], &high)) {
                printf("ERR NUM\n");
            } else if (!within_range(low, 0, 100) ||
                       !within_range(high, 0, 100) || low > high) {
                printf("ERR RANGE\n");
            } else {
                query_list(store, args[0], args[1], low, high);
            }
        }
    } else if (strcmp(command, "RANK") == 0) {
        if (count != 2) {
            printf("ERR ARGS\n");
        } else {
            int limit = 0;
            if (!parse_int_strict(args[0], &limit)) {
                printf("ERR NUM\n");
            } else if (!within_range(limit, 1, 1000000)) {
                printf("ERR RANGE\n");
            } else if (strcmp(args[1], "*") != 0 &&
                       !valid_token(args[1], MAX_CATEGORY_LEN)) {
                printf("ERR TOKEN\n");
            } else {
                rank_print(store, limit, args[1]);
            }
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (count > 1) {
            printf("ERR ARGS\n");
        } else {
            const char *category = "*";
            if (count == 1) {
                category = args[0];
            }
            if (strcmp(category, "*") != 0 &&
                !valid_token(category, MAX_CATEGORY_LEN)) {
                printf("ERR TOKEN\n");
            } else {
                stats_print(store, category);
            }
        }
    } else if (strcmp(command, "BATCH") == 0) {
        int affected = 0;
        int code = batch_command(store, history, count, args, &affected);
        if (code != RES_OK) {
            print_error(code);
        } else {
            printf("OK BATCH %d\n", affected);
        }
    } else if (strcmp(command, "HISTORY") == 0) {
        if (count == 0) {
            printf("HISTORY %d\n", history_count(history));
        } else {
            printf("ERR ARGS\n");
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 0) {
            printf("ERR ARGS\n");
        } else {
            int remaining = history_undo(history, store);
            if (remaining < 0) {
                printf("ERR NO_UNDO\n");
            } else {
                printf("OK UNDO %d\n", remaining);
            }
        }
    } else {
        printf("ERR CMD\n");
    }
    return 0;
}

int main(void) {
    static Store store;
    static History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int argc = split_tokens(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (argc < 0) {
            printf("ERR ARGS\n");
            continue;
        }
        if (dispatch(tokens, argc, &store, &history)) {
            break;
        }
    }
    return 0;
}
