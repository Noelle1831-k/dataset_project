#include "app.h"

static void dispatch(Store *st, History *hist, char **tokens, int count) {
    const char *verb = tokens[0];
    int argc = count - 1;
    if (strcmp(verb, "ADD") == 0 || strcmp(verb, "INCOME") == 0) {
        if (argc < 2 || argc > 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_word_token(tokens[1])) {
            printf("ERR SYNTAX\n");
            return;
        }
        int amount = 0;
        const char *code = "SYNTAX";
        if (!parse_positive_token(tokens[2], &amount, &code)) {
            printf("ERR %s\n", code);
            return;
        }
        int has_note = argc == 3;
        if (has_note && !parse_word_token(tokens[3])) {
            printf("ERR SYNTAX\n");
            return;
        }
        const char *kind = strcmp(verb, "ADD") == 0 ? "exp" : "inc";
        mutate_add(st, hist, kind, tokens[1], amount, has_note, has_note ? tokens[3] : "-");
        return;
    }
    if (strcmp(verb, "DEL") == 0 || strcmp(verb, "TOP") == 0 || strcmp(verb, "LIMIT") == 0) {
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        int value = 0;
        const char *code = "SYNTAX";
        if (!parse_positive_token(tokens[1], &value, &code)) {
            printf("ERR %s\n", code);
            return;
        }
        if (strcmp(verb, "DEL") == 0) {
            mutate_delete(st, hist, value);
        } else if (strcmp(verb, "LIMIT") == 0) {
            mutate_limit(st, hist, value);
        } else {
            ranking_top(st, value);
        }
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int eid = 0;
        int amount = 0;
        const char *code = "SYNTAX";
        if (!parse_positive_token(tokens[1], &eid, &code) || !parse_positive_token(tokens[2], &amount, &code)) {
            printf("ERR %s\n", code);
            return;
        }
        mutate_update(st, hist, eid, amount);
        return;
    }
    if (strcmp(verb, "UNDO") == 0 || strcmp(verb, "STATS") == 0 || strcmp(verb, "BALANCE") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (strcmp(verb, "UNDO") == 0) {
            mutate_undo(st, hist);
        } else if (strcmp(verb, "STATS") == 0) {
            analytics_stats(st);
        } else {
            analytics_balance(st);
        }
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        if (argc > 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (argc == 1) {
            if (!parse_word_token(tokens[1])) {
                printf("ERR SYNTAX\n");
                return;
            }
            query_list(st, tokens[1]);
        } else {
            query_list(st, NULL);
        }
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store store;
    store_init(&store);
    History hist;
    history_init(&hist);
    char line[1024];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count);
    }
    store_free(&store);
    history_free(&hist);
    return 0;
}
