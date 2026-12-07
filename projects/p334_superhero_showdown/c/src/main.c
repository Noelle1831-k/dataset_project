#include "app.h"

void report_command(Store *store, char **tokens, int count,
                    char *output, size_t capacity) {
    if (count < 2) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    uppercase(tokens[1]);
    if (strcmp(tokens[1], "TOP") == 0) {
        report_top(store, tokens, count, output, capacity);
    } else if (strcmp(tokens[1], "HERO") == 0) {
        report_hero(store, tokens, count, output, capacity);
    } else if (strcmp(tokens[1], "RANGE") == 0) {
        report_range(store, tokens, count, output, capacity);
    } else if (strcmp(tokens[1], "STATS") == 0) {
        if (count != 2) {
            appendf(output, capacity, "ERR ARG");
        } else {
            report_stats(store, output, capacity);
        }
    } else if (strcmp(tokens[1], "FIND") == 0) {
        report_find(store, tokens, count, output, capacity);
    } else {
        appendf(output, capacity, "ERR MODE");
    }
}

void undo_command(Store *store, History *history, char **tokens, int count,
                  char *output, size_t capacity) {
    if (count != 2) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    ParseResult steps = parse_bounded(tokens[1], 0, 512);
    if (!result_ok(steps)) {
        appendf(output, capacity, "ERR %s", steps.code);
        return;
    }
    int restored = history_undo(history, store, (int)steps.value);
    appendf(output, capacity, "OK UNDO %d", restored);
}

void dispatch(Store *store, History *history, char **tokens, int count,
              char *output, size_t capacity) {
    uppercase(tokens[0]);
    if (strcmp(tokens[0], "INIT") == 0) {
        if (count != 1) {
            appendf(output, capacity, "ERR ARG");
        } else {
            store_reset(store);
            history_clear(history);
            appendf(output, capacity, "OK INIT");
        }
    } else if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(store, history, tokens, count, output, capacity);
    } else if (strcmp(tokens[0], "TRAIN") == 0) {
        cmd_train(store, history, tokens, count, output, capacity);
    } else if (strcmp(tokens[0], "FIGHT") == 0) {
        cmd_fight(store, history, tokens, count, output, capacity);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        undo_command(store, history, tokens, count, output, capacity);
    } else if (strcmp(tokens[0], "REPORT") == 0) {
        report_command(store, tokens, count, output, capacity);
    } else {
        appendf(output, capacity, "ERR CMD");
    }
}

int run(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[8192];
    char output[OUTPUT_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        uppercase(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        output[0] = '\0';
        dispatch(&store, &history, tokens, count, output, sizeof(output));
        printf("%s\n", output);
    }
    history_free(&history);
    return 0;
}

int main(void) {
    return run();
}
