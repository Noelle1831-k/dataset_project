#include "app.h"

void init_world(World *w) {
    w->inited = false;
    w->capacity = 0;
    w->count = 0;
    w->total_reward = 0;
    w->total_damage = 0;
    w->tracks = 0;
    w->hunted = 0;
    w->escaped = 0;
    w->undos = 0;
    w->hist_count = 0;
}

void reset_world(World *w, int capacity) {
    init_world(w);
    w->inited = true;
    w->capacity = capacity;
}

Monster *find_monster(World *w, int monster_id) {
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].id == monster_id) {
            return &w->roster[i];
        }
    }
    return NULL;
}

bool remove_monster(World *w, int monster_id) {
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].id == monster_id) {
            for (int j = i; j + 1 < w->count; j++) {
                w->roster[j] = w->roster[j + 1];
            }
            w->count -= 1;
            return true;
        }
    }
    return false;
}

int active_count(const World *w) {
    int count = 0;
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].status == STATUS_ACTIVE) {
            count += 1;
        }
    }
    return count;
}

long long active_hp_total(const World *w) {
    long long total = 0;
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].status == STATUS_ACTIVE) {
            total += (long long)w->roster[i].hp;
        }
    }
    return total;
}

int max_active_threat(const World *w) {
    int best = 0;
    for (int i = 0; i < w->count; i++) {
        if (w->roster[i].status == STATUS_ACTIVE && w->roster[i].threat > best) {
            best = w->roster[i].threat;
        }
    }
    return best;
}
