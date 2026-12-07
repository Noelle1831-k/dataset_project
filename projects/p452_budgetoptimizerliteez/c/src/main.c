#include "app.h"

static void trim_line(char *line) {
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        line[length - 1] = '\0';
        length -= 1;
    }
    size_t start = 0;
    while (line[start] != '\0' && isspace((unsigned char)line[start])) {
        start += 1;
    }
    if (start > 0) {
        size_t pos = 0;
        while (line[start + pos] != '\0') {
            line[pos] = line[start + pos];
            pos += 1;
        }
        line[pos] = '\0';
    }
}

static void dispatch(Store *st, const char *line) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count = tokenize_line(line, tokens);
    if (count <= 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        handle_add(st, tokens, count);
    } else if (strcmp(tokens[0], "UPD") == 0) {
        handle_upd(st, tokens, count);
    } else if (strcmp(tokens[0], "DEL") == 0) {
        handle_del(st, tokens, count);
    } else if (strcmp(tokens[0], "GOAL") == 0) {
        handle_goal(st, tokens, count);
    } else if (strcmp(tokens[0], "LIST") == 0) {
        handle_list(st, tokens, count);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        handle_rank(st, tokens, count);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        handle_stats(st);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        handle_undo(st);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Store store;
    char line[MAX_LINE];
    memset(&store, 0, sizeof(store));
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        if (strcmp(line, "QUIT") == 0) {
            break;
        }
        dispatch(&store, line);
    }
    return 0;
}
