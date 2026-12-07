/* Progression slots: id lookup, deterministic ordering and capacity scans. */

#include "app.h"

static int id_compare(const void *pa, const void *pb) {
    const char *a = (const char *)pa;
    const char *b = (const char *)pb;
    return strcmp(a, b);
}

int store_exists(App *app, const char *pid) {
    int i;
    for (i = 0; i < MAX_PROGS; ++i) {
        if (app->progs[i].used && strcmp(app->progs[i].id, pid) == 0) {
            return 1;
        }
    }
    return 0;
}

Prog *store_get(App *app, const char *pid) {
    int i;
    for (i = 0; i < MAX_PROGS; ++i) {
        if (app->progs[i].used && strcmp(app->progs[i].id, pid) == 0) {
            return &app->progs[i];
        }
    }
    return NULL;
}

int store_count(App *app) {
    return app->count;
}

int store_create(App *app, const char *pid, const char *key, const char *mode,
                 const Chord *chords, int n) {
    int i;
    Prog *slot = NULL;
    if (store_exists(app, pid)) {
        return 0;
    }
    for (i = 0; i < MAX_PROGS; ++i) {
        if (!app->progs[i].used) {
            slot = &app->progs[i];
            break;
        }
    }
    if (slot == NULL) {
        return 0;
    }
    memset(slot, 0, sizeof(Prog));
    slot->used = 1;
    strcpy(slot->id, pid);
    strcpy(slot->key, key);
    strcpy(slot->mode, mode);
    slot->n = n;
    memcpy(slot->chords, chords, sizeof(Chord) * (size_t)n);
    app->count += 1;
    return 1;
}

int store_set_chords(App *app, const char *pid, const Chord *chords, int n) {
    Prog *prog = store_get(app, pid);
    if (prog == NULL) {
        return 0;
    }
    memcpy(prog->chords, chords, sizeof(Chord) * (size_t)n);
    prog->n = n;
    return 1;
}

int store_remove(App *app, const char *pid) {
    Prog *prog = store_get(app, pid);
    if (prog == NULL) {
        return 0;
    }
    prog->used = 0;
    prog->n = 0;
    app->count -= 1;
    return 1;
}

int store_ids(App *app, char ids[][MAX_ID_LEN + 1], int cap) {
    int i;
    int total = 0;
    for (i = 0; i < MAX_PROGS; ++i) {
        if (!app->progs[i].used) {
            continue;
        }
        if (total >= cap) {
            break;
        }
        strcpy(ids[total], app->progs[i].id);
        total += 1;
    }
    qsort(ids, (size_t)total, sizeof(ids[0]), id_compare);
    return total;
}

int store_total_chords(App *app) {
    int i;
    int total = 0;
    for (i = 0; i < MAX_PROGS; ++i) {
        if (app->progs[i].used) {
            total += app->progs[i].n;
        }
    }
    return total;
}

int store_longest(App *app) {
    int i;
    int best = 0;
    for (i = 0; i < MAX_PROGS; ++i) {
        if (!app->progs[i].used) {
            continue;
        }
        if (app->progs[i].n > best) {
            best = app->progs[i].n;
        }
    }
    return best;
}
