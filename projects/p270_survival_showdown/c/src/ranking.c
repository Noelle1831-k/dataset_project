#include "app.h"

int compare_enemies(const Enemy *left, const Enemy *right) {
    if (left->bounty != right->bounty) {
        return left->bounty > right->bounty ? -1 : 1;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    return strcmp(left->eid, right->eid);
}

void rank_enemies(const Enemy *items, int count, Enemy *out) {
    int index = 0;
    while (index < count) {
        out[index] = items[index];
        index += 1;
    }
    int pos = 1;
    while (pos < count) {
        Enemy current = out[pos];
        int hole = pos;
        while (hole > 0 && compare_enemies(&current, &out[hole - 1]) < 0) {
            out[hole] = out[hole - 1];
            hole -= 1;
        }
        out[hole] = current;
        pos += 1;
    }
}

const Enemy *best_enemy(const Enemy *items, int count) {
    const Enemy *best = NULL;
    int index = 0;
    while (index < count) {
        if (best == NULL || compare_enemies(&items[index], best) < 0) {
            best = &items[index];
        }
        index += 1;
    }
    return best;
}

void top_ids(const Enemy *items, int count, int k, char *out, size_t size) {
    if (count == 0) {
        strcpy(out, "-");
        return;
    }
    Enemy picked[MAX_ENEMIES];
    rank_enemies(items, count, picked);
    int stop = k < count ? k : count;
    size_t used = 0;
    out[0] = '\0';
    int index = 0;
    while (index < stop) {
        if (index > 0 && used + 1 < size) {
            out[used] = ',';
            used += 1;
            out[used] = '\0';
        }
        size_t length = strlen(picked[index].eid);
        if (used + length >= size) {
            length = size - used - 1;
        }
        memcpy(out + used, picked[index].eid, length);
        used += length;
        out[used] = '\0';
        index += 1;
    }
}

int top_bounty(const Enemy *items, int count) {
    const Enemy *best = best_enemy(items, count);
    if (best == NULL) {
        return 0;
    }
    return best->bounty;
}
