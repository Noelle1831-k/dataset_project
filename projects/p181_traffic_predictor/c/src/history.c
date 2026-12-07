#include "app.h"

static void blank_obs(Obs *obs) {
    obs->used = 0;
    obs->vehicles = 0;
    obs->speed = 0;
    obs->occ = 0;
}

static void trim_history(History *hist) {
    if (hist->count >= MAX_HISTORY) {
        int i = 1;
        while (i < hist->count) {
            hist->items[i - 1] = hist->items[i];
            i += 1;
        }
        hist->count -= 1;
    }
}

void history_record_add(History *hist, int sid) {
    trim_history(hist);
    Action *act = &hist->items[hist->count];
    act->kind = 1;
    act->sid = sid;
    act->hour = -1;
    act->had_prev = 0;
    blank_obs(&act->prev);
    hist->count += 1;
}

void history_record_del(History *hist, const Segment *seg) {
    trim_history(hist);
    Action *act = &hist->items[hist->count];
    act->kind = 2;
    act->sid = seg->sid;
    act->hour = -1;
    act->had_prev = 0;
    blank_obs(&act->prev);
    take_snapshot(seg, &act->snap);
    hist->count += 1;
}

void history_record_obs(History *hist, int sid, int hour, int had_prev, const Obs *prev) {
    trim_history(hist);
    Action *act = &hist->items[hist->count];
    act->kind = 3;
    act->sid = sid;
    act->hour = hour;
    act->had_prev = had_prev;
    if (had_prev && prev != NULL) {
        act->prev = *prev;
    } else {
        blank_obs(&act->prev);
    }
    hist->count += 1;
}

void history_undo(History *hist, Store *st, char *out, int cap) {
    if (hist->count == 0) {
        out_add(out, cap, "ERR EMPTY");
        return;
    }
    hist->count -= 1;
    Action *act = &hist->items[hist->count];
    if (act->kind == 1) {
        store_remove(st, act->sid);
        out_add(out, cap, "OK UNDO ADD");
        return;
    }
    if (act->kind == 2) {
        Segment *seg = store_alloc(st, act->sid, act->snap.name, act->snap.cls,
                                   act->snap.lanes, act->snap.length_m);
        if (seg != NULL) {
            apply_snapshot(seg, &act->snap);
        }
        out_add(out, cap, "OK UNDO DEL");
        return;
    }
    Segment *seg = store_find(st, act->sid);
    if (seg != NULL) {
        if (act->had_prev) {
            Obs prev = act->prev;
            put_obs(seg, act->hour, prev.vehicles, prev.speed, prev.occ, NULL);
        } else {
            clear_obs(seg, act->hour);
        }
    }
    out_add(out, cap, "OK UNDO OBS");
}
