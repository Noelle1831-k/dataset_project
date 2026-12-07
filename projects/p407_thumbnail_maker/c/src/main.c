#include "app.h"
#include <ctype.h>

static char *trim_line(char *line) {
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return start;
}

static void dispatch(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (strcmp(tokens[0], "CREATE") == 0) {
        cmd_create(state, tokens, count, out);
    } else if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(state, tokens, count, out);
    } else if (strcmp(tokens[0], "FILTER") == 0) {
        cmd_filter(state, tokens, count, out);
    } else if (strcmp(tokens[0], "REMOVE") == 0) {
        cmd_remove(state, tokens, count, out);
    } else if (strcmp(tokens[0], "EXPORT") == 0) {
        cmd_export(state, tokens, count, out);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        run_query(state, tokens, count, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        undo_command(state, tokens, count, out);
    } else {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
    }
}

int main(void) {
    State state;
    state_init(&state);
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char out[OUT_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_line(line);
        if (*text == '\0') {
            continue;
        }
        int count = split_line(text, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("BYE\n");
            break;
        }
        dispatch(&state, tokens, count, out);
        printf("%s\n", out);
    }
    return 0;
}
