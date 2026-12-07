#include "app.h"
#include <ctype.h>

static int blank_line(const char *line) {
    for (size_t i = 0; line[i] != '\0'; i += 1) {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
    }
    return 1;
}

void handle_command(const char *command, const char *rest, Store *store, History *history, char *out, size_t out_cap) {
    char name[MAX_NAME + 1];
    char tail[1024];
    if (strcmp(command, "SET") == 0) {
        split_first(rest, name, sizeof(name), tail, sizeof(tail));
        if (name[0] == '\0' || tail[0] == '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        if (!valid_name(name)) {
            snprintf(out, out_cap, "ERR BAD_NAME");
            return;
        }
        cmd_set(store, history, name, tail, out, out_cap);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        split_first(rest, name, sizeof(name), tail, sizeof(tail));
        if (name[0] == '\0' || tail[0] != '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        if (!valid_name(name)) {
            snprintf(out, out_cap, "ERR BAD_NAME");
            return;
        }
        cmd_delete(store, history, name, out, out_cap);
        return;
    }
    if (strcmp(command, "GET") == 0) {
        split_first(rest, name, sizeof(name), tail, sizeof(tail));
        if (name[0] == '\0' || tail[0] != '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        if (!valid_name(name)) {
            snprintf(out, out_cap, "ERR BAD_NAME");
            return;
        }
        cmd_get(store, name, out, out_cap);
        return;
    }
    if (strcmp(command, "EVAL") == 0) {
        if (rest[0] == '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        cmd_eval(store, rest, out, out_cap);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (rest[0] != '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        cmd_stats(store, out, out_cap);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        int limit = parse_count(rest);
        if (limit < 0) {
            snprintf(out, out_cap, "ERR BAD_ARG");
            return;
        }
        cmd_top(store, limit, out, out_cap);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (rest[0] != '\0') {
            snprintf(out, out_cap, "ERR BAD_ARGS");
            return;
        }
        if (!history_undo(history, store)) {
            snprintf(out, out_cap, "ERR NO_HISTORY");
            return;
        }
        snprintf(out, out_cap, "UNDO OK");
        return;
    }
    snprintf(out, out_cap, "ERR BAD_CMD");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    char command[64];
    char rest[2048];
    char out[20000];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            length -= 1;
            line[length] = '\0';
        }
        if (blank_line(line)) {
            continue;
        }
        split_command(line, command, sizeof(command), rest, sizeof(rest));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        handle_command(command, rest, &store, &history, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
