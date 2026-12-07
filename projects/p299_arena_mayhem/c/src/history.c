#include "app.h"

int do_undo(Arena *arena, History *history, const Tokens *args, Result *res) {
    int count = 1;
    const char *err = NULL;
    if (args->count > 1) {
        return result_error(res, "SYNTAX");
    }
    if (args->count == 1) {
        err = parse_bounded(args->items[0], 1, MAX_UNDO, &count);
        if (err != NULL) {
            return result_error(res, err);
        }
    }
    if (!history_undo(history, arena, count)) {
        return result_error(res, "NO_UNDO");
    }
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "OK UNDO %d %d", count, arena->tick);
    return 1;
}
