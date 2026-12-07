#include "app.h"

static bool dispatch(State *state, History *hist, const char *cmd,
                     char *args[], int argc, const char **err) {
    if (strcmp(cmd, "CANVAS") == 0) {
        return cmd_canvas(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "IMAGE") == 0) {
        return cmd_image(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "FRAME") == 0) {
        return cmd_frame(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "PLACE") == 0) {
        return cmd_place(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "GEOM") == 0) {
        return cmd_geom(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "DROP") == 0) {
        return cmd_drop(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return cmd_undo(state, hist, args, argc, err);
    }
    if (strcmp(cmd, "LIST") == 0) {
        return cmd_list(state, args, argc, err);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return cmd_rank(state, args, argc, err);
    }
    if (strcmp(cmd, "STATS") == 0) {
        return cmd_stats(state, args, argc, err);
    }
    *err = "E_CMD";
    return false;
}

int main(void) {
    char line[1024];
    char *tokens[MAX_TOKENS];
    State state;
    History hist;
    state_init(&state);
    history_init(&hist, UNDO_DEPTH);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        const char *err = NULL;
        bool printed = dispatch(&state, &hist, tokens[0], tokens + 1,
                                count - 1, &err);
        if (err != NULL) {
            printf("ERR %s\n", err);
        } else if (!printed) {
            printf("OK\n");
        }
    }
    free(hist.stack);
    return 0;
}
