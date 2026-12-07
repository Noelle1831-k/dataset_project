#include "app.h"

const char *dispatch(Store *store, History *history,
                     const ParsedLine *parsed, int *quit) {
    *quit = 0;
    if (strcmp(parsed->command, "INIT") == 0) {
        return cmd_init(store, history, parsed);
    }
    if (strcmp(parsed->command, "ADD") == 0) {
        return cmd_add(store, history, parsed);
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        return cmd_update(store, history, parsed);
    }
    if (strcmp(parsed->command, "DEL") == 0) {
        return cmd_delete(store, history, parsed);
    }
    if (strcmp(parsed->command, "UNDO") == 0) {
        return cmd_undo(store, history, parsed);
    }
    if (strcmp(parsed->command, "QUERY") == 0) {
        return cmd_query(store, parsed);
    }
    if (strcmp(parsed->command, "RANK") == 0) {
        return cmd_rank(store, parsed);
    }
    if (strcmp(parsed->command, "STATS") == 0) {
        return cmd_stats(store, parsed);
    }
    if (strcmp(parsed->command, "QUIT") == 0) {
        if (parsed->argc != 0) {
            return "ERR SYNTAX";
        }
        *quit = 1;
        return NULL;
    }
    return "ERR SYNTAX";
}

static char *read_line(FILE *input) {
    size_t capacity = 128;
    size_t length = 0;
    char *buffer = (char *)malloc(capacity);
    int character = 0;
    if (buffer == NULL) {
        return NULL;
    }
    while ((character = fgetc(input)) != EOF) {
        if (length + 1 >= capacity) {
            char *grown;
            capacity = capacity * 2;
            grown = (char *)realloc(buffer, capacity);
            if (grown == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = grown;
        }
        if (character == '\n') {
            break;
        }
        buffer[length] = (char)character;
        length += 1;
    }
    if (character == EOF && length == 0) {
        free(buffer);
        return NULL;
    }
    buffer[length] = '\0';
    return buffer;
}

int main(void) {
    Store store;
    History history;
    char *line;
    int quit = 0;
    store_init(&store);
    history_init(&history);
    while ((line = read_line(stdin)) != NULL) {
        ParsedLine parsed;
        const char *error = NULL;
        int status = parse_line(line, &parsed, &error);
        if (status < 0) {
            printf("%s\n", error);
        } else if (status > 0) {
            error = dispatch(&store, &history, &parsed, &quit);
            if (error != NULL) {
                printf("%s\n", error);
            }
        }
        free(line);
        if (quit) {
            break;
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
