#include "app.h"

void execute_command(Store *store, History *history,
                     char **parts, int count, char *out, size_t cap) {
    char command[16];
    Outcome outcome;
    command_name(parts[0], command, sizeof(command));
    if (strcmp(command, "ADD") == 0) {
        outcome = add_note(store, parts, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        outcome = update_note(store, parts, count);
    } else if (strcmp(command, "DEL") == 0) {
        outcome = delete_note(store, parts, count);
    } else if (strcmp(command, "BATCH") == 0) {
        outcome = batch_update(store, parts, count);
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        history_undo(store, history, out, cap);
        return;
    } else if (strcmp(command, "QUERY") == 0) {
        render_query(store, parts, count, out, cap);
        return;
    } else if (strcmp(command, "TOP") == 0) {
        render_top(store, parts, count, out, cap);
        return;
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        summarize(store, out, cap);
        return;
    } else {
        snprintf(out, cap, "ERR UNKNOWN");
        return;
    }
    if (outcome.has_record) {
        history_remember(history, &outcome.record);
    }
    snprintf(out, cap, "%s", outcome.message);
}

int main(void) {
    Store store;
    History history;
    char line[4096];
    char output[OUTPUT_CAP];
    char *parts[16];
    int count;
    char command[16];
    if (!store_init(&store, STORE_CAPACITY)) {
        return 1;
    }
    history_init(&history, 20000);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        count = split_line(line, parts, 16);
        if (count == 0) {
            continue;
        }
        command_name(parts[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        execute_command(&store, &history, parts, count, output, sizeof(output));
        printf("%s\n", output);
    }
    history_destroy(&history);
    store_destroy(&store);
    return 0;
}
