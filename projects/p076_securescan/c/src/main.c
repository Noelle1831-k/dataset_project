#include "app.h"

void dispatch_command(char **tokens, int count, Store *store, History *history, FILE *out) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        mutation_add(store, history, count - 1, tokens + 1, out);
        return;
    }
    if (strcmp(command, "SCAN") == 0) {
        mutation_scan(store, history, count - 1, tokens + 1, out);
        return;
    }
    if (strcmp(command, "VERIFY") == 0) {
        mutation_verify(store, history, count - 1, tokens + 1, out);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        mutation_update(store, history, count - 1, tokens + 1, out);
        return;
    }
    if (strcmp(command, "DELETE") == 0) {
        mutation_delete(store, history, count - 1, tokens + 1, out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            fprintf(out, "ERR ARG\n");
            return;
        }
        history_undo(history, store, out);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (count < 2) {
            fprintf(out, "ERR ARG\n");
            return;
        }
        int argc = count - 2;
        if (strcmp(tokens[1], "STATS") == 0) {
            report_stats(store, argc, tokens + 2, out);
            return;
        }
        if (strcmp(tokens[1], "TOP") == 0) {
            report_top(store, argc, tokens + 2, out);
            return;
        }
        if (strcmp(tokens[1], "RANGE") == 0) {
            report_range(store, argc, tokens + 2, out);
            return;
        }
        if (strcmp(tokens[1], "ALERTS") == 0) {
            report_alerts(store, argc, tokens + 2, out);
            return;
        }
        fprintf(out, "ERR ARG\n");
        return;
    }
    fprintf(out, "ERR CMD\n");
}

void run_engine(FILE *input, FILE *output) {
    char line[4096];
    char *tokens[MAX_TOKENS];
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), input) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EOF") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            fprintf(output, "ERR ARG\n");
            continue;
        }
        dispatch_command(tokens, count, &store, &history, output);
    }
    history_free(&history);
    store_free(&store);
}

int main(void) {
    run_engine(stdin, stdout);
    return 0;
}
