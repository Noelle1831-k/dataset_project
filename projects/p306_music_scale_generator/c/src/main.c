#include "app.h"

static void upper_token(const char *token, char *out, size_t out_size) {
    size_t length = strlen(token);
    if (length >= out_size) {
        length = out_size - 1;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[index] = ch;
    }
    out[length] = '\0';
}

void cmd_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count > 2) {
        printf("ERR ARG\n");
        return;
    }
    int steps = 1;
    if (count == 2) {
        long long value = 0;
        if (!parse_int(tokens[1], &value)) {
            printf("ERR ARG\n");
            return;
        }
        if (value < 1 || value > MAX_HISTORY) {
            printf("ERR ARG\n");
            return;
        }
        steps = (int)value;
    }
    if (history->count < steps) {
        printf("ERR UNDO\n");
        return;
    }
    int done = history_undo(history, steps, store);
    printf("OK UNDO %d\n", done);
}

static void dispatch(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    char verb[TOKEN_LEN];
    upper_token(tokens[0], verb, sizeof(verb));
    if (strcmp(verb, "DEFINE") == 0) {
        cmd_define(store, history, tokens, count);
    } else if (strcmp(verb, "UPDATE") == 0) {
        cmd_update(store, history, tokens, count);
    } else if (strcmp(verb, "DELETE") == 0) {
        cmd_delete(store, history, tokens, count);
    } else if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(store, history, tokens, count);
    } else if (strcmp(verb, "NOTES") == 0) {
        cmd_notes(store, tokens, count);
    } else if (strcmp(verb, "RANK") == 0) {
        cmd_rank(store, tokens, count);
    } else if (strcmp(verb, "STATS") == 0) {
        cmd_stats(store, tokens, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = split_tokens(line, tokens);
        if (count == 0) {
            continue;
        }
        char verb[TOKEN_LEN];
        upper_token(tokens[0], verb, sizeof(verb));
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
