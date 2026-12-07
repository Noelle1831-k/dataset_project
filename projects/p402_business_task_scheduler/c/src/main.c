#include "app.h"

static Store g_state;

void dispatch(Store *state, char **tokens, int count) {
    char command[TITLE_LIMIT + 1];
    upper_word(tokens[0], command, sizeof command);
    if (strcmp(command, "ADD") == 0) {
        apply_add(state, tokens, count);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        apply_update(state, tokens, count);
        return;
    }
    if (strcmp(command, "ASSIGN") == 0) {
        apply_assign(state, tokens, count);
        return;
    }
    if (strcmp(command, "PROGRESS") == 0) {
        apply_progress(state, tokens, count);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        apply_del(state, tokens, count);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            emit_error("SYNTAX");
            return;
        }
        undo(state);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        list_tasks(state, tokens, count);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        rank_tasks(state, tokens, count);
        return;
    }
    if (strcmp(command, "SCHED") == 0) {
        sched(state, tokens, count);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        stats(state, tokens, count);
        return;
    }
    emit_error("SYNTAX");
}

int main(void) {
    static char line[4096];
    char *tokens[MAX_TOKENS];
    char command[TITLE_LIMIT + 1];
    init_store(&g_state);
    while (fgets(line, sizeof line, stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        upper_word(tokens[0], command, sizeof command);
        if (strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                emit_error("SYNTAX");
                continue;
            }
            break;
        }
        dispatch(&g_state, tokens, count);
    }
    return 0;
}
