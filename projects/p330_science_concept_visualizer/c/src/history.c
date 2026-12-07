#include "app.h"

#define OUT_MAX 512

char *undo_command(Store *store, History *hist,
                   char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 1) {
        return "ERR BAD_ARGS";
    }
    long long steps = 0;
    if (!parse_int(args[0], &steps)) {
        return "ERR BAD_NUM";
    }
    if (steps < 1 || steps > UNDO_LIMIT) {
        return "ERR BAD_RANGE";
    }
    int applied = history_undo(hist, store, (int)steps);
    if (applied == 0) {
        return "ERR NO_HISTORY";
    }
    snprintf(out, OUT_MAX, "OK UNDO %d", applied);
    return out;
}
