#include "app.h"

void record(State *state, const char *action, const Shape *shape) {
    HistoryRec *rec;
    int i;
    if (state->hcount >= MAX_HISTORY) {
        for (i = 1; i < MAX_HISTORY; i += 1) {
            state->history[i - 1] = state->history[i];
        }
        state->hcount = MAX_HISTORY - 1;
    }
    rec = &state->history[state->hcount];
    snprintf(rec->type, sizeof(rec->type), "%s", action);
    rec->shape = *shape;
    state->hcount += 1;
}

int undo(State *state, HistoryRec *rec) {
    int index;
    if (state->hcount == 0) {
        return 0;
    }
    state->hcount -= 1;
    *rec = state->history[state->hcount];
    if (strcmp(rec->type, "DEF") == 0) {
        index = find_index(state, rec->shape.id);
        if (index >= 0) {
            Shape removed;
            remove_at(state, index, &removed);
        }
        return 1;
    }
    index = find_index(state, rec->shape.id);
    if (index >= 0) {
        state->shapes[index] = rec->shape;
    } else if (!add_shape(state, &rec->shape)) {
        return 2;
    }
    return 1;
}

int cmd_undo(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    HistoryRec rec;
    int status;
    (void)toks;
    if (n != 1) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    status = undo(state, &rec);
    if (status == 0) {
        printf("ERR EMPTY\n");
        return 0;
    }
    if (status == 2) {
        printf("ERR FULL\n");
        return 0;
    }
    printf("OK UNDO %s %s\n", rec.type, rec.shape.id);
    return 1;
}
