#include "app.h"

static int read_line(FILE *input, char **buffer, size_t *capacity) {
    size_t length = 0;
    int ch;
    while ((ch = fgetc(input)) != EOF && ch != '\n') {
        if (length + 1 >= *capacity) {
            size_t next = *capacity > 0 ? *capacity * 2 : 128;
            char *grown = (char *)realloc(*buffer, next);
            if (grown == NULL) {
                fprintf(stderr, "ERR MEMORY\n");
                exit(1);
            }
            *buffer = grown;
            *capacity = next;
        }
        (*buffer)[length] = (char)ch;
        length += 1;
    }
    if (length == 0 && ch == EOF) {
        return -1;
    }
    (*buffer)[length] = '\0';
    return (int)length;
}

int dispatch(State *state, char **tokens, int count) {
    const char *command = tokens[0];
    char **args = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "ADD") == 0) {
        cmd_add(state, args, argc);
    } else if (strcmp(command, "EDIT") == 0) {
        cmd_edit(state, args, argc);
    } else if (strcmp(command, "REMOVE") == 0) {
        cmd_remove(state, args, argc);
    } else if (strcmp(command, "LINK") == 0) {
        cmd_link(state, args, argc);
    } else if (strcmp(command, "FLOW") == 0) {
        cmd_flow(state, args, argc);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(state, args, argc);
    } else if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        const char *action = undo_last(state);
        if (action == NULL) {
            printf("ERR NO_UNDO\n");
        } else {
            printf("UNDO %s\n", action);
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 0;
}

int main(void) {
    State state;
    store_init(&state);
    history_init(&state);
    char *line = NULL;
    size_t capacity = 0;
    while (read_line(stdin, &line, &capacity) >= 0) {
        char *tokens[MAX_TOKENS];
        int count = parse_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, tokens, count);
    }
    free(line);
    history_clear(&state);
    store_free(&state);
    return 0;
}
