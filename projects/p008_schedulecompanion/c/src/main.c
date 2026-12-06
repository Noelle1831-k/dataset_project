#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "core.h"
#include "algo.h"

static int line_is_blank(const char *s) {
    int i;
    for (i = 0; s[i] != '\0'; i++) {
        char ch = s[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    Store store;
    History history;
    store.count = 0;
    store.capacity = MAX_TASKS;
    store.tasks = calloc((size_t)store.capacity, sizeof(Task));
    if (store.tasks == NULL) {
        return 1;
    }
    history_init(&history);
    for (int i = 0; i < MAX_HISTORY; i++) {
        history.entries[i].tasks = calloc((size_t)store.capacity, sizeof(Task));
        history.entries[i].count = 0;
        if (history.entries[i].tasks == NULL) {
            return 1;
        }
    }
    char line[LINE_BUF];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *nl = strchr(line, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        if (line_is_blank(line)) {
            continue;
        }
        TokenList tl;
        int n = split_tokens(line, &tl);
        if (n == 0) {
            continue;
        }
        if (strcmp(tl.tokens[0], "QUIT") == 0 || strcmp(tl.tokens[0], "EOF") == 0) {
            break;
        }
        dispatch_line(&store, &history, &tl);
    }
    for (int i = 0; i < MAX_HISTORY; i++) {
        free(history.entries[i].tasks);
    }
    free(store.tasks);
    return 0;
}
