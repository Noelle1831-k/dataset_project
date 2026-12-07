#include "app.h"

void history_init(History *h) {
    h->depth = 0;
}

int history_depth(const History *h) {
    return h->depth;
}

void history_push(History *h, const char *name, const World *w) {
    if (h->depth >= MAX_HISTORY) {
        free(h->entries[0].snap);
        int i = 1;
        while (i < h->depth) {
            h->entries[i - 1] = h->entries[i];
            i += 1;
        }
        h->depth -= 1;
    }
    World *snap = (World *)malloc(sizeof(World));
    if (snap == NULL) {
        return;
    }
    w_snapshot(snap, w);
    strncpy(h->entries[h->depth].name, name, sizeof(h->entries[h->depth].name) - 1);
    h->entries[h->depth].name[sizeof(h->entries[h->depth].name) - 1] = '\0';
    h->entries[h->depth].snap = snap;
    h->depth += 1;
}

void do_undo(World *w, History *h, char *out) {
    if (h->depth == 0) {
        strcpy(out, "ERR EMPTY");
        return;
    }
    h->depth -= 1;
    World *snap = h->entries[h->depth].snap;
    char name[16];
    strncpy(name, h->entries[h->depth].name, sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';
    w_restore(w, snap);
    free(snap);
    snprintf(out, OUT_LEN, "OK UNDO %s", name);
}
