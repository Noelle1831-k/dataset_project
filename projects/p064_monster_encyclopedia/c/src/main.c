#include "app.h"

static int dispatch(Store *state, char (*tokens)[MAX_TOKEN_LEN], int count) {
    char cmd[16];
    char out[OUT_MAX];
    HistoryEntry entry;
    entry.op[0] = '\0';
    copy_token(cmd, sizeof(cmd), tokens[0]);
    to_upper(cmd);
    if (strcmp(cmd, "QUIT") == 0) {
        if (count > 1) {
            printf("ERR ARG\n");
            return 1;
        }
        return 0;
    }
    buf_reset(out);
    ResultCode code = RC_CMD;
    if (strcmp(cmd, "ADD") == 0) {
        code = add_monster(state, &tokens[1], count - 1, out, &entry);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        code = update_monster(state, &tokens[1], count - 1, out, &entry);
    } else if (strcmp(cmd, "DEFEAT") == 0) {
        code = defeat_monster(state, &tokens[1], count - 1, out, &entry);
    } else if (strcmp(cmd, "QUERY") == 0) {
        code = query_detail(state, &tokens[1], count - 1, out);
    } else if (strcmp(cmd, "SEARCH") == 0) {
        code = query_search(state, &tokens[1], count - 1, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        code = analytics_stats(state, &tokens[1], count - 1, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (count > 1) {
            code = RC_ARG;
        } else {
            code = history_undo(state, out);
        }
    }
    if (code != RC_OK) {
        printf("ERR %s\n", code_name(code));
        return 1;
    }
    history_record(state, &entry, entry.op[0] != '\0');
    printf("%s\n", out);
    return 1;
}

int main(void) {
    static Store state;
    static char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    char line[LINE_MAX_LEN];
    store_init(&state);
    history_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (dispatch(&state, tokens, count) == 0) {
            break;
        }
    }
    return 0;
}
