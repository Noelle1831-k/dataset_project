#include "app.h"

static int dispatch(State *state, char tokens[][TOKEN_MAX], int count,
                    char lines[][OUT_MAX]) {
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        init_planner(state, tokens, count, lines[0]);
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        add_exercise(state, tokens, count, lines[0]);
        return 1;
    }
    if (strcmp(command, "UPDATE") == 0) {
        update_exercise(state, tokens, count, lines[0]);
        return 1;
    }
    if (strcmp(command, "REMOVE") == 0) {
        remove_exercise(state, tokens, count, lines[0]);
        return 1;
    }
    if (strcmp(command, "LOG") == 0) {
        log_session(state, tokens, count, lines[0]);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!state->ready) {
            copy_text(lines[0], OUT_MAX, "ERR NO_INIT");
            return 1;
        }
        if (count != 1) {
            copy_text(lines[0], OUT_MAX, "ERR SYNTAX");
            return 1;
        }
        char kind[8];
        char ex_id[ID_MAX];
        if (!undo_action(state, kind, ex_id)) {
            copy_text(lines[0], OUT_MAX, "ERR NO_UNDO");
            return 1;
        }
        snprintf(lines[0], OUT_MAX, "OK UNDO %s %s", kind, ex_id);
        return 1;
    }
    if (strcmp(command, "QUERY") == 0) {
        return execute_query(state, tokens, count, lines);
    }
    copy_text(lines[0], OUT_MAX, "ERR UNKNOWN");
    return 1;
}

int main(void) {
    State state;
    blank_state(&state);
    char line[1024];
    char tokens[16][TOKEN_MAX];
    char lines[MAX_LINES][OUT_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                return 0;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        int line_count = dispatch(&state, tokens, count, lines);
        for (int index = 0; index < line_count; index += 1) {
            printf("%s\n", lines[index]);
        }
    }
    return 0;
}
