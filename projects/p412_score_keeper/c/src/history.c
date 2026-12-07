#include "app.h"

bool parse_count(const TokenList *args, int *out) {
    if (args->count == 0) {
        *out = 1;
        return true;
    }
    if (args->count > 1) {
        return false;
    }
    long long value = 0;
    if (!parse_int(args->items[0], &value)) {
        return false;
    }
    if (value < 1 || value > 1000) {
        return false;
    }
    *out = (int)value;
    return true;
}

void handle_undo(State *state, const TokenList *args) {
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    int count = 0;
    if (!parse_count(args, &count)) {
        if (args->count > 1) {
            printf("ERR UNDO_ARGS\n");
        } else {
            printf("ERR UNDO_RANGE\n");
        }
        return;
    }
    int removed = undo_events(state, count);
    printf("OK UNDO n=%d left=%d\n", removed, state->event_count);
}
