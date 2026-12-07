#include "app.h"

void capture_state(const World *w, Snapshot *snap) {
    snap->count = w->count;
    for (int i = 0; i < w->count; i++) {
        snap->roster[i] = w->roster[i];
    }
    snap->total_reward = w->total_reward;
    snap->total_damage = w->total_damage;
    snap->tracks = w->tracks;
    snap->hunted = w->hunted;
    snap->escaped = w->escaped;
}

void restore_state(World *w, const Snapshot *snap) {
    w->count = snap->count;
    for (int i = 0; i < snap->count; i++) {
        w->roster[i] = snap->roster[i];
    }
    w->total_reward = snap->total_reward;
    w->total_damage = snap->total_damage;
    w->tracks = snap->tracks;
    w->hunted = snap->hunted;
    w->escaped = snap->escaped;
}

void record_state(World *w) {
    if (w->hist_count >= MAX_UNDO) {
        for (int i = 0; i + 1 < w->hist_count; i++) {
            w->history[i] = w->history[i + 1];
        }
        w->hist_count -= 1;
    }
    capture_state(w, &w->history[w->hist_count]);
    w->hist_count += 1;
}

int rollback(World *w, int steps) {
    int popped = 0;
    while (popped < steps && w->hist_count > 0) {
        w->hist_count -= 1;
        restore_state(w, &w->history[w->hist_count]);
        popped += 1;
    }
    if (popped > 0) {
        w->undos += popped;
    }
    return popped;
}
