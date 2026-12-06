#include "app.h"

static bool needs_init(const char *name) {
    if (strcmp(name, "CONFIG") == 0) {
        return true;
    }
    if (strcmp(name, "DROP") == 0) {
        return true;
    }
    if (strcmp(name, "UNDO") == 0) {
        return true;
    }
    if (strcmp(name, "QUERY") == 0) {
        return true;
    }
    if (strcmp(name, "LIST") == 0) {
        return true;
    }
    if (strcmp(name, "RANK") == 0) {
        return true;
    }
    if (strcmp(name, "STATS") == 0) {
        return true;
    }
    if (strcmp(name, "STATE") == 0) {
        return true;
    }
    return false;
}

static void upper_text(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
        index += 1;
    }
}

void dispatch(State *state, const TokenList *tokens) {
    char name[TOKEN_SIZE];
    size_t width = strlen(tokens->items[0]);
    if (width >= TOKEN_SIZE) {
        width = TOKEN_SIZE - 1;
    }
    memcpy(name, tokens->items[0], width);
    name[width] = '\0';
    upper_text(name);
    long long values[TOKEN_COUNT];
    if (strcmp(name, "INIT") == 0) {
        bool ok = parse_args(tokens, 4, values);
        cmd_init(state, values, ok);
        return;
    }
    if (needs_init(name) && !state->inited) {
        printf("ERR NOT_INIT\n");
        return;
    }
    if (strcmp(name, "CONFIG") == 0) {
        bool ok = parse_args(tokens, 3, values);
        cmd_config(state, values, ok);
        return;
    }
    if (strcmp(name, "DROP") == 0) {
        cmd_drop(state, tokens);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        Snapshot snapshot;
        if (!undo(state, &snapshot)) {
            printf("ERR HISTORY_EMPTY\n");
            return;
        }
        printf("OK UNDO %s %d\n", snapshot.kind, snapshot.ref);
        return;
    }
    if (strcmp(name, "QUERY") == 0) {
        cmd_query(state, tokens);
        return;
    }
    if (strcmp(name, "LIST") == 0) {
        cmd_list(state, tokens);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        cmd_rank(state, tokens);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        if (tokens->count != 1) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        cmd_stats(state);
        return;
    }
    if (strcmp(name, "STATE") == 0) {
        if (tokens->count != 1) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        cmd_state(state);
        return;
    }
    printf("ERR UNKNOWN_CMD\n");
}

int main(void) {
    State state = make_store(6, 2, 3, 1);
    char line[LINE_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_text(line);
        if (line[0] == '\0') {
            continue;
        }
        TokenList tokens;
        if (tokenize(line, &tokens) <= 0) {
            continue;
        }
        char name[TOKEN_SIZE];
        size_t width = strlen(tokens.items[0]);
        if (width >= TOKEN_SIZE) {
            width = TOKEN_SIZE - 1;
        }
        memcpy(name, tokens.items[0], width);
        name[width] = '\0';
        upper_text(name);
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        dispatch(&state, &tokens);
    }
    return 0;
}
