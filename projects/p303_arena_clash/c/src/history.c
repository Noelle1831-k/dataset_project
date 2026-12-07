#include "app.h"

void history_record(History *hist, const ArenaState *st) {
    history_push(hist, st);
}

bool history_can_undo(const History *hist) {
    return hist->depth > 0;
}

int do_undo(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    ArenaState restored;
    (void)max_out;
    if (toks->count != 1) {
        fmt_line(out[0], "ERR ARGS");
        return 1;
    }
    if (!history_can_undo(hist)) {
        fmt_line(out[0], "ERR NO_UNDO");
        return 1;
    }
    history_pop(hist, &restored);
    *st = restored;
    fmt_line(out[0], "OK UNDO %d", st->tick);
    return 1;
}
