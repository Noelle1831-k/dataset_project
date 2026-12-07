#include "app.h"

static void copy_token(char *dest, const char *source) {
    size_t length = strlen(source);
    if (length > TOKEN_MAX - 1) {
        length = TOKEN_MAX - 1;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
}

static void report_dispatch(Store *store, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    if (token_count < 2) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    char mode[TOKEN_MAX];
    copy_token(mode, tokens[1]);
    to_lower(mode);
    if (strcmp(mode, "all") == 0 && token_count == 2) {
        report_all(store, result);
        return;
    }
    if (strcmp(mode, "open") == 0 && token_count == 2) {
        report_open(store, result);
        return;
    }
    if (strcmp(mode, "done") == 0 && token_count == 2) {
        report_done(store, result);
        return;
    }
    if (strcmp(mode, "overdue") == 0 && token_count == 2) {
        report_overdue(store, result);
        return;
    }
    if (strcmp(mode, "stats") == 0 && token_count == 2) {
        report_stats(store, result);
        return;
    }
    if (strcmp(mode, "due") == 0) {
        report_due(store, tokens + 2, token_count - 2, result);
        return;
    }
    if (strcmp(mode, "task") == 0) {
        report_task(store, tokens + 2, token_count - 2, result);
        return;
    }
    if (strcmp(mode, "top") == 0) {
        report_top(store, tokens + 2, token_count - 2, result);
        return;
    }
    result_add(result, "ERR SYNTAX");
}

void handle_command(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, int *ready, Result *result) {
    char command[TOKEN_MAX];
    copy_token(command, tokens[0]);
    to_upper(command);
    if (strcmp(command, "INIT") == 0) {
        *ready = 1;
        cmd_init(store, history, tokens, token_count, result);
        return;
    }
    if (!*ready) {
        result_add(result, "ERR NO_INIT");
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, tokens, token_count, result);
    } else if (strcmp(command, "LOG") == 0) {
        cmd_log(store, history, tokens, token_count, result);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, history, tokens, token_count, result);
    } else if (strcmp(command, "DAY") == 0) {
        cmd_day(store, history, tokens, token_count, result);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, history, tokens, token_count, result);
    } else if (strcmp(command, "REPORT") == 0) {
        report_dispatch(store, tokens, token_count, result);
    } else {
        result_add(result, "ERR UNKNOWN");
    }
}

int main(void) {
    Store store;
    History history;
    Result result;
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int ready = 0;
    store_init(&store, 0);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_MAX];
        copy_token(command, tokens[0]);
        to_upper(command);
        if (strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        result_clear(&result);
        handle_command(&store, &history, tokens, count, &ready, &result);
        for (int i = 0; i < result.count; i += 1) {
            printf("%s\n", result.lines[i]);
        }
    }
    return 0;
}
