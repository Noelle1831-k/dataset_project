#include "app.h"

void history_push(Store *st) {
    if (st->hist_len == MAX_HISTORY) {
        free(st->hist[0].ds);
        for (int pos = 1; pos < st->hist_len; pos += 1) {
            st->hist[pos - 1] = st->hist[pos];
        }
        st->hist_len -= 1;
    }
    Snapshot *snap = &st->hist[st->hist_len];
    size_t count = st->nds > 0 ? (size_t)st->nds : 1;
    snap->ds = (Dataset *)malloc(sizeof(Dataset) * count);
    if (snap->ds == NULL) {
        return;
    }
    for (int idx = 0; idx < st->nds; idx += 1) {
        copy_dataset(&snap->ds[idx], &st->datasets[idx]);
    }
    snap->nds = st->nds;
    st->hist_len += 1;
}

void cmd_undo(Store *st, char **argv, int argc, char *out) {
    if (argc > 1) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int steps = 1;
    if (argc == 1 && !parse_k(argv[0], &steps)) {
        strcpy(out, "ERR BAD_ARG");
        return;
    }
    if (steps == 0) {
        snprintf(out, OUT_CAP, "OK UNDO 0 %d", st->hist_len);
        return;
    }
    if (st->hist_len == 0) {
        strcpy(out, "ERR NO_HISTORY");
        return;
    }
    int applied = steps < st->hist_len ? steps : st->hist_len;
    for (int step = 0; step < applied; step += 1) {
        st->hist_len -= 1;
        Snapshot *snap = &st->hist[st->hist_len];
        int count = snap->nds;
        for (int idx = 0; idx < count; idx += 1) {
            copy_dataset(&st->datasets[idx], &snap->ds[idx]);
        }
        st->nds = count;
        free(snap->ds);
        snap->ds = NULL;
    }
    snprintf(out, OUT_CAP, "OK UNDO %d %d", applied, st->hist_len);
}
