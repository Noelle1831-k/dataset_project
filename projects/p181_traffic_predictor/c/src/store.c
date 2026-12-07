#include "app.h"

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
    st->count = 0;
    int i = 0;
    while (i < MAX_SEGMENTS) {
        st->segs[i].used = 0;
        st->segs[i].sid = 0;
        int hour = 0;
        while (hour < MAX_OBS_PER_SEG) {
            st->segs[i].obs[hour].used = 0;
            st->segs[i].obs[hour].vehicles = 0;
            st->segs[i].obs[hour].speed = 0;
            st->segs[i].obs[hour].occ = 0;
            hour += 1;
        }
        i += 1;
    }
}

Segment *store_find(Store *st, int sid) {
    int i = 0;
    while (i < MAX_SEGMENTS) {
        if (st->segs[i].used && st->segs[i].sid == sid) {
            return &st->segs[i];
        }
        i += 1;
    }
    return NULL;
}

Segment *store_alloc(Store *st, int sid, const char *name, const char *cls, int lanes, int length_m) {
    if (st->count >= MAX_SEGMENTS) {
        return NULL;
    }
    if (store_find(st, sid) != NULL) {
        return NULL;
    }
    int i = 0;
    while (i < MAX_SEGMENTS) {
        Segment *seg = &st->segs[i];
        if (!seg->used) {
            seg->used = 1;
            seg->sid = sid;
            snprintf(seg->name, NAME_CAP, "%s", name);
            snprintf(seg->cls, CLASS_CAP, "%s", cls);
            seg->lanes = lanes;
            seg->length_m = length_m;
            int hour = 0;
            while (hour < MAX_OBS_PER_SEG) {
                seg->obs[hour].used = 0;
                seg->obs[hour].vehicles = 0;
                seg->obs[hour].speed = 0;
                seg->obs[hour].occ = 0;
                hour += 1;
            }
            st->count += 1;
            return seg;
        }
        i += 1;
    }
    return NULL;
}

int store_remove(Store *st, int sid) {
    Segment *seg = store_find(st, sid);
    if (seg == NULL) {
        return 0;
    }
    seg->used = 0;
    st->count -= 1;
    return 1;
}

int store_collect(Store *st, Segment **out, int cap) {
    int n = 0;
    int i = 0;
    while (i < MAX_SEGMENTS && n < cap) {
        if (st->segs[i].used) {
            out[n] = &st->segs[i];
            n += 1;
        }
        i += 1;
    }
    int a = 1;
    while (a < n) {
        Segment *cur = out[a];
        int b = a - 1;
        while (b >= 0 && out[b]->sid > cur->sid) {
            out[b + 1] = out[b];
            b -= 1;
        }
        out[b + 1] = cur;
        a += 1;
    }
    return n;
}

Obs *slot_of(Segment *seg, int hour) {
    if (hour < 0 || hour >= MAX_OBS_PER_SEG) {
        return NULL;
    }
    if (!seg->obs[hour].used) {
        return NULL;
    }
    return &seg->obs[hour];
}

int put_obs(Segment *seg, int hour, int vehicles, int speed, int occ, Obs *prev) {
    Obs *cell = &seg->obs[hour];
    int had_prev = cell->used;
    if (had_prev && prev != NULL) {
        *prev = *cell;
    }
    cell->used = 1;
    cell->vehicles = vehicles;
    cell->speed = speed;
    cell->occ = occ;
    return had_prev;
}

void clear_obs(Segment *seg, int hour) {
    Obs *cell = &seg->obs[hour];
    cell->used = 0;
    cell->vehicles = 0;
    cell->speed = 0;
    cell->occ = 0;
}

void take_snapshot(const Segment *seg, Snapshot *snap) {
    snprintf(snap->name, NAME_CAP, "%s", seg->name);
    snprintf(snap->cls, CLASS_CAP, "%s", seg->cls);
    snap->lanes = seg->lanes;
    snap->length_m = seg->length_m;
    int hour = 0;
    while (hour < MAX_OBS_PER_SEG) {
        snap->obs[hour] = seg->obs[hour];
        hour += 1;
    }
}

void apply_snapshot(Segment *seg, const Snapshot *snap) {
    snprintf(seg->name, NAME_CAP, "%s", snap->name);
    snprintf(seg->cls, CLASS_CAP, "%s", snap->cls);
    seg->lanes = snap->lanes;
    seg->length_m = snap->length_m;
    int hour = 0;
    while (hour < MAX_OBS_PER_SEG) {
        seg->obs[hour] = snap->obs[hour];
        hour += 1;
    }
}
