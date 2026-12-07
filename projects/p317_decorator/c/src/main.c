#include "app.h"

void lines_init(Lines *lines) {
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

void lines_free(Lines *lines) {
    free(lines->items);
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

void lines_push(Lines *lines, const char *text) {
    if (lines->count >= lines->capacity) {
        int capacity = lines->capacity == 0 ? 8 : lines->capacity * 2;
        char (*grown)[LINE_BUFFER] = (char (*)[LINE_BUFFER])realloc(
            lines->items, (size_t)capacity * sizeof(char[LINE_BUFFER]));
        if (grown == NULL) {
            return;
        }
        lines->items = grown;
        lines->capacity = capacity;
    }
    snprintf(lines->items[lines->count], LINE_BUFFER, "%s", text);
    lines->count += 1;
}

void dispatch(Store *store, History *history, char **fields, int count, Lines *lines) {
    Command command;
    char error[8];
    if (!parse_mutation(fields, count, &command, error)) {
        char line[LINE_BUFFER];
        snprintf(line, LINE_BUFFER, "ERR %s", error);
        lines_push(lines, line);
        return;
    }
    if (strcmp(command.name, "QUERY") != 0) {
        char output[LINE_BUFFER];
        apply_command(store, history, &command, output);
        lines_push(lines, output);
        return;
    }
    if (strcmp(command.words[0], "list") == 0 || strcmp(command.words[0], "filter") == 0 ||
        strcmp(command.words[0], "box") == 0 || strcmp(command.words[0], "find") == 0) {
        run_query(store, &command, lines);
        return;
    }
    if (strcmp(command.words[0], "top") == 0) {
        run_top(store, command.nums[0], command.words[1], lines);
        return;
    }
    if (strcmp(command.words[0], "hist") == 0) {
        run_hist(store, command.words[1], lines);
        return;
    }
    if (strcmp(command.words[0], "stats") == 0) {
        run_stats(store, lines);
        return;
    }
    lines_push(lines, "ERR CMD");
}

int run_stream(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history, 2000);
    char input[512];
    while (fgets(input, (int)sizeof(input), stdin) != NULL) {
        char *fields[MAX_FIELDS];
        int count = tokenize(input, fields, MAX_FIELDS);
        if (count == 0) {
            continue;
        }
        if (strcmp(fields[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        Lines lines;
        lines_init(&lines);
        dispatch(&store, &history, fields, count, &lines);
        for (int i = 0; i < lines.count; ++i) {
            printf("%s\n", lines.items[i]);
        }
        lines_free(&lines);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_stream();
}
