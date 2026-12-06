#include "app.h"

void history_clear(History *h) {
    h->head = 0;
    h->count = 0;
}

void history_push(History *h, HistEntry e) {
    int pos = (h->head + h->count) % MAX_HISTORY;
    h->entries[pos] = e;
    if (h->count == MAX_HISTORY) {
        h->head = (h->head + 1) % MAX_HISTORY;
    } else {
        h->count += 1;
    }
}

static bool history_pop(History *h, HistEntry *out) {
    if (h->count == 0) {
        return false;
    }
    int pos = (h->head + h->count - 1) % MAX_HISTORY;
    *out = h->entries[pos];
    h->count -= 1;
    return true;
}

int history_undo(Store *st, History *h, int n) {
    int done = 0;
    while (done < n) {
        HistEntry e;
        if (!history_pop(h, &e)) {
            break;
        }
        if (e.kind == 0) {
            store_remove_exp(st, e.eid);
        } else if (e.kind == 1) {
            store_remove_trial(st, e.tid);
        } else if (e.kind == 2) {
            Experiment *exp = store_get_exp(st, e.eid);
            if (exp != NULL) {
                exp->state = e.prev;
            }
        }
        done += 1;
    }
    return done;
}

void cmd_undo(Store *st, History *h, char **parts, int nparts) {
    if (nparts != 2) {
        printf("ERR BAD_ARG\n");
        return;
    }
    long long n = 0;
    if (!parse_positive(parts[1], &n)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int want = (int)n;
    if (want > h->count) {
        want = h->count;
    }
    int done = history_undo(st, h, want);
    printf("OK UNDO %d\n", done);
}
