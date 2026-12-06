#include "app.h"

static void trim_line(char *line) {
    size_t length = strlen(line);
    while (length > 0) {
        char ch = line[length - 1];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            line[length - 1] = '\0';
            length -= 1;
        } else {
            break;
        }
    }
    size_t start = 0;
    while (line[start] == ' ' || line[start] == '\t') {
        start += 1;
    }
    if (start > 0) {
        size_t i = 0;
        while (line[start + i] != '\0') {
            line[i] = line[start + i];
            i += 1;
        }
        line[i] = '\0';
    }
}

static void report(const char *status) {
    printf("%s\n", status);
}

void dispatch(Store *store, History *history, char *tokens[], int count) {
    char *args[MAX_TOKENS];
    int argc = count - 1;
    int i = 0;
    while (i < argc) {
        args[i] = tokens[i + 1];
        i += 1;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    const char *status = NULL;
    if (strcmp(tokens[0], "ADD") == 0) {
        status = cmd_add(store, args, argc, &entry);
        if (strcmp(status, "OK") != 0) {
            report(status);
            return;
        }
        history_push(history, &entry);
        report("OK");
        return;
    }
    if (strcmp(tokens[0], "MILESTONE") == 0) {
        status = cmd_milestone(store, args, argc, &entry);
        if (strcmp(status, "OK") != 0) {
            report(status);
            return;
        }
        history_push(history, &entry);
        report("OK");
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        status = cmd_update(store, args, argc, &entry);
        if (strcmp(status, "OK") != 0) {
            report(status);
            return;
        }
        history_push(history, &entry);
        report("OK");
        return;
    }
    if (strcmp(tokens[0], "DEL") == 0) {
        status = cmd_delete(store, args, argc, &entry);
        if (strcmp(status, "OK") != 0) {
            report(status);
            return;
        }
        history_push(history, &entry);
        report("OK");
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (argc != 0) {
            report("ERR ARGS");
            return;
        }
        const char *code = history_undo(history, store);
        if (code[0] != '\0') {
            report(code);
            return;
        }
        report("OK");
        return;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        run_query(store, args, argc);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        run_rank(store, args, argc);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        run_stats(store, args, argc);
        return;
    }
    report("ERR CMD");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char buffer[4096];
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        trim_line(buffer);
        if (buffer[0] == '\0') {
            continue;
        }
        char *tokens[MAX_TOKENS];
        int count = tokenize(buffer, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
