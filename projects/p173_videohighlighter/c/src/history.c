#include "app.h"

void history_init(History *hist) {
    hist->len = 0;
    hist->dropped = 0;
}

int history_depth(const History *hist) {
    return hist->len;
}

void history_push(Store *store, History *hist) {
    Store *snap;
    while (hist->len >= HISTORY_LIMIT) {
        int j = 0;
        free(hist->snaps[0]);
        while (j + 1 < hist->len) {
            hist->snaps[j] = hist->snaps[j + 1];
            j += 1;
        }
        hist->len -= 1;
        hist->dropped += 1;
    }
    snap = store_snapshot(store);
    if (snap == NULL) {
        return;
    }
    hist->snaps[hist->len] = snap;
    hist->len += 1;
}

void history_free(History *hist) {
    int i = 0;
    while (i < hist->len) {
        free(hist->snaps[i]);
        hist->snaps[i] = NULL;
        i += 1;
    }
    hist->len = 0;
}

void cmd_undo(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    if (tokens == NULL) {
        out_add(out, "ERR CMD");
        return;
    }
    Store *snap;
    if (ntok != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (hist->len == 0) {
        out_add(out, "ERR EMPTY");
        return;
    }
    hist->len -= 1;
    snap = hist->snaps[hist->len];
    store_restore(store, snap);
    free(snap);
    hist->snaps[hist->len] = NULL;
    out_addf(out, "OK UNDO %d", history_depth(hist));
}
