#include "app.h"

#include <stdarg.h>

void out_init(Out *out, char *storage, size_t capacity) {
    out->data = storage;
    out->length = 0;
    out->capacity = capacity;
    if (capacity > 0) {
        storage[0] = '\0';
    }
}

void out_append(Out *out, const char *format, ...) {
    if (out->length >= out->capacity) {
        return;
    }
    va_list args;
    va_start(args, format);
    int written = vsnprintf(out->data + out->length, out->capacity - out->length,
                            format, args);
    va_end(args);
    if (written > 0) {
        size_t add = (size_t)written;
        if (add >= out->capacity - out->length) {
            add = out->capacity - out->length - 1;
        }
        out->length += add;
    }
}

static int execute(Store *store, History *history, const char *line, Out *out,
                   int *should_stop) {
    Tokens tokens;
    tokenize_line(line, &tokens);
    *should_stop = 0;
    if (tokens.count == 0) {
        return 1;
    }
    char command[8];
    if (!parse_command(&tokens, command)) {
        out_append(out, "ERR SYNTAX");
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        int capacity = 100;
        if (tokens.count == 2) {
            const char *error = NULL;
            if (!parse_range(tokens.items[1], 1, 200, &capacity, &error)) {
                out_append(out, "ERR %s", error);
                return 1;
            }
        }
        store_reset(store, capacity);
        history_clear(history);
        out_append(out, "OK INIT %d", capacity);
        return 1;
    }
    const char *error = NULL;
    int success = 1;
    if (strcmp(command, "ADD") == 0) {
        success = add_quest(store, history, &tokens, out, &error);
    } else if (strcmp(command, "UPDATE") == 0) {
        success = update_quest(store, history, &tokens, out, &error);
    } else if (strcmp(command, "DELETE") == 0) {
        success = delete_quest(store, history, &tokens, out, &error);
    } else if (strcmp(command, "UNDO") == 0) {
        char action[8];
        char qid[ID_LEN];
        if (!history_undo(history, store, action, qid)) {
            out_append(out, "ERR NO_UNDO");
        } else {
            out_append(out, "OK UNDO %s %s", action, qid);
        }
        return 1;
    } else if (strcmp(command, "QUERY") == 0) {
        success = query_one(store, &tokens, out, &error);
    } else if (strcmp(command, "LIST") == 0) {
        success = list_quests(store, &tokens, out, &error);
    } else if (strcmp(command, "TOP") == 0) {
        int limit = 0;
        if (!parse_range(tokens.items[1], 1, 200, &limit, &error)) {
            success = 0;
        } else {
            rank_quests(store, limit, out);
        }
    } else if (strcmp(command, "STATS") == 0) {
        stats_report(store, out);
    } else {
        out_append(out, "OK BYE");
        *should_stop = 1;
        return 1;
    }
    if (!success) {
        out_append(out, "ERR %s", error);
    }
    return 1;
}

int main(void) {
    Store store;
    History history;
    char line[MAX_LINE];
    char buffer[MAX_OUTPUT];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Out output;
        int should_stop = 0;
        out_init(&output, buffer, sizeof(buffer));
        execute(&store, &history, line, &output, &should_stop);
        if (output.length > 0) {
            printf("%s\n", output.data);
        }
        if (should_stop) {
            break;
        }
    }
    return 0;
}
