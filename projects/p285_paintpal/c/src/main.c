#include "app.h"

static void pp_command_new(Store *state, char **args, int count) {
    int width = 0;
    int height = 0;
    const char *err = NULL;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!pp_int_in(args[0], 1, 10000, &width, &err)) {
        printf("%s\n", err);
        return;
    }
    if (!pp_int_in(args[1], 1, 10000, &height, &err)) {
        printf("%s\n", err);
        return;
    }
    pp_reset_canvas(state, width, height);
    printf("OK NEW %d %d\n", width, height);
}

static void pp_dispatch(Store *state, char **args, int count) {
    if (strcmp(args[0], "NEW") == 0) {
        pp_command_new(state, args + 1, count - 1);
        return;
    }
    if (!state->ready) {
        printf("ERR CANVAS\n");
        return;
    }
    if (strcmp(args[0], "STROKE") == 0) {
        pp_add_stroke(state, args + 1, count - 1);
    } else if (strcmp(args[0], "MODIFY") == 0) {
        pp_modify_stroke(state, args + 1, count - 1);
    } else if (strcmp(args[0], "DELETE") == 0) {
        pp_delete_stroke(state, args + 1, count - 1);
    } else if (strcmp(args[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            pp_undo(state);
        }
    } else if (strcmp(args[0], "QUERY") == 0) {
        pp_query(state, args + 1, count - 1);
    } else if (strcmp(args[0], "STATS") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            pp_stats(state);
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    Store state;
    char line[8192];
    char *tokens[64];
    pp_store_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = pp_split(line, tokens, 64);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        pp_dispatch(&state, tokens, count);
    }
    return 0;
}
