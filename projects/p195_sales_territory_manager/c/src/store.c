#include "app.h"

static int grow_reps(Store *st) {
    int cap;
    Rep *next;
    if (st->rep_count < st->rep_cap) {
        return 1;
    }
    cap = st->rep_cap == 0 ? 8 : st->rep_cap * 2;
    next = (Rep *)realloc(st->reps, sizeof(Rep) * (size_t)cap);
    if (next == NULL) {
        return 0;
    }
    st->reps = next;
    st->rep_cap = cap;
    return 1;
}

static int grow_terrs(Store *st) {
    int cap;
    Terr *next;
    if (st->terr_count < st->terr_cap) {
        return 1;
    }
    cap = st->terr_cap == 0 ? 8 : st->terr_cap * 2;
    next = (Terr *)realloc(st->terrs, sizeof(Terr) * (size_t)cap);
    if (next == NULL) {
        return 0;
    }
    st->terrs = next;
    st->terr_cap = cap;
    return 1;
}

void store_init(Store *st) {
    st->reps = NULL;
    st->rep_count = 0;
    st->rep_cap = 0;
    st->terrs = NULL;
    st->terr_count = 0;
    st->terr_cap = 0;
}

void store_free(Store *st) {
    free(st->reps);
    free(st->terrs);
    store_init(st);
}

Rep *store_find_rep(Store *st, const char *rid) {
    int i;
    for (i = 0; i < st->rep_count; i += 1) {
        if (strcmp(st->reps[i].rid, rid) == 0) {
            return &st->reps[i];
        }
    }
    return NULL;
}

Terr *store_find_terr(Store *st, const char *tid) {
    int i;
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].tid, tid) == 0) {
            return &st->terrs[i];
        }
    }
    return NULL;
}

int store_add_rep(Store *st, const char *rid, const char *name) {
    Rep *item;
    if (!grow_reps(st)) {
        return 0;
    }
    item = &st->reps[st->rep_count];
    app_copy_str(item->rid, MAX_ID_LEN + 1, rid);
    app_copy_str(item->name, MAX_NAME_LEN + 1, name);
    item->active = 1;
    st->rep_count += 1;
    return 1;
}

int store_add_terr(Store *st, const char *tid, const char *name, long long quota, const char *region) {
    Terr *item;
    if (!grow_terrs(st)) {
        return 0;
    }
    item = &st->terrs[st->terr_count];
    app_copy_str(item->tid, MAX_ID_LEN + 1, tid);
    app_copy_str(item->name, MAX_NAME_LEN + 1, name);
    item->quota = quota;
    app_copy_str(item->region, MAX_ID_LEN + 1, region);
    item->sales = 0;
    item->rep[0] = '\0';
    st->terr_count += 1;
    return 1;
}

int store_drop_rep(Store *st, const char *rid) {
    int i;
    int found = -1;
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].rep, rid) == 0) {
            st->terrs[i].rep[0] = '\0';
        }
    }
    for (i = 0; i < st->rep_count; i += 1) {
        if (strcmp(st->reps[i].rid, rid) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return 0;
    }
    for (i = found; i + 1 < st->rep_count; i += 1) {
        st->reps[i] = st->reps[i + 1];
    }
    st->rep_count -= 1;
    return 1;
}

int store_assigned_count(Store *st, const char *rid) {
    int i;
    int count = 0;
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].rep, rid) == 0) {
            count += 1;
        }
    }
    return count;
}

int store_snapshot(const Store *st, Snapshot *out) {
    out->reps = NULL;
    out->rep_count = 0;
    out->terrs = NULL;
    out->terr_count = 0;
    if (st->rep_count > 0) {
        out->reps = (Rep *)malloc(sizeof(Rep) * (size_t)st->rep_count);
        if (out->reps == NULL) {
            return 0;
        }
        memcpy(out->reps, st->reps, sizeof(Rep) * (size_t)st->rep_count);
        out->rep_count = st->rep_count;
    }
    if (st->terr_count > 0) {
        out->terrs = (Terr *)malloc(sizeof(Terr) * (size_t)st->terr_count);
        if (out->terrs == NULL) {
            free(out->reps);
            out->reps = NULL;
            out->rep_count = 0;
            return 0;
        }
        memcpy(out->terrs, st->terrs, sizeof(Terr) * (size_t)st->terr_count);
        out->terr_count = st->terr_count;
    }
    return 1;
}

int store_restore(Store *st, const Snapshot *snap) {
    int i;
    store_free(st);
    for (i = 0; i < snap->rep_count; i += 1) {
        if (!store_add_rep(st, snap->reps[i].rid, snap->reps[i].name)) {
            return 0;
        }
        st->reps[i].active = snap->reps[i].active;
    }
    for (i = 0; i < snap->terr_count; i += 1) {
        Terr *item = NULL;
        if (!store_add_terr(st, snap->terrs[i].tid, snap->terrs[i].name, snap->terrs[i].quota, snap->terrs[i].region)) {
            return 0;
        }
        item = &st->terrs[i];
        item->sales = snap->terrs[i].sales;
        app_copy_str(item->rep, MAX_ID_LEN + 1, snap->terrs[i].rep);
    }
    return 1;
}

void snapshot_free(Snapshot *snap) {
    free(snap->reps);
    free(snap->terrs);
    snap->reps = NULL;
    snap->terrs = NULL;
    snap->rep_count = 0;
    snap->terr_count = 0;
}
