#include "app.h"

static bool parse_values(char tokens[][TOKEN_SIZE], int *x1, int *x2, int *y) {
    return parse_value(tokens[2], x1) && parse_value(tokens[3], x2) &&
           parse_value(tokens[4], y);
}

static void emit_result(const char *error) {
    if (error == NULL) {
        printf("OK\n");
    } else {
        printf("%s\n", error);
    }
}

int main(void) {
    Store store;
    History history;
    char line[1024];
    char tokens[TOKEN_COUNT][TOKEN_SIZE];
    if (!store_init(&store) || !history_init(&history)) {
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_COUNT);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        if (strcmp(tokens[0], "ADD") == 0) {
            if (count != 5) {
                printf("ERR ARGS\n");
                continue;
            }
            int record_id = 0;
            int x1 = 0;
            int x2 = 0;
            int y = 0;
            if (!parse_id(tokens[1], &record_id) ||
                !parse_values(tokens, &x1, &x2, &y)) {
                printf("ERR INT\n");
                continue;
            }
            emit_result(mut_add(&store, &history, record_id, x1, x2, y));
            continue;
        }
        if (strcmp(tokens[0], "UPDATE") == 0) {
            if (count != 5) {
                printf("ERR ARGS\n");
                continue;
            }
            int record_id = 0;
            int x1 = 0;
            int x2 = 0;
            int y = 0;
            if (!parse_id(tokens[1], &record_id) ||
                !parse_values(tokens, &x1, &x2, &y)) {
                printf("ERR INT\n");
                continue;
            }
            emit_result(mut_update(&store, &history, record_id, x1, x2, y));
            continue;
        }
        if (strcmp(tokens[0], "DEL") == 0) {
            if (count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            int record_id = 0;
            if (!parse_id(tokens[1], &record_id)) {
                printf("ERR INT\n");
                continue;
            }
            emit_result(mut_delete(&store, &history, record_id));
            continue;
        }
        if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                printf("ERR ARGS\n");
                continue;
            }
            printf("%s\n", history_undo(&store, &history));
            continue;
        }
        if (strcmp(tokens[0], "QUERY") == 0) {
            if (count != 3) {
                printf("ERR ARGS\n");
                continue;
            }
            int low = 0;
            int high = 0;
            if (!parse_value(tokens[1], &low) ||
                !parse_value(tokens[2], &high)) {
                printf("ERR INT\n");
                continue;
            }
            if (low > high) {
                printf("ERR RANGE\n");
                continue;
            }
            query_command(&store, low, high);
            continue;
        }
        if (strcmp(tokens[0], "PREDICT") == 0) {
            if (count != 4) {
                printf("ERR ARGS\n");
                continue;
            }
            int k = 0;
            int x1 = 0;
            int x2 = 0;
            if (!parse_k(tokens[1], &k) || !parse_value(tokens[2], &x1) ||
                !parse_value(tokens[3], &x2)) {
                printf("ERR INT\n");
                continue;
            }
            predict_command(&store, k, x1, x2);
            continue;
        }
        if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                printf("ERR ARGS\n");
                continue;
            }
            stats_command(&store);
            continue;
        }
        printf("ERR CMD\n");
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
