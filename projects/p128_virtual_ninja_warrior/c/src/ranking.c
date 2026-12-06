#include "app.h"

int comes_after(const Enemy *left, const Enemy *right) {
    if (left->threat < right->threat) {
        return 1;
    }
    if (left->threat == right->threat && left->id > right->id) {
        return 1;
    }
    return 0;
}

void rank_enemies(const Enemy *items, int count, Enemy *out) {
    for (int index = 0; index < count; index += 1) {
        out[index] = items[index];
    }
    for (int index = 1; index < count; index += 1) {
        Enemy current = out[index];
        int scan = index - 1;
        while (scan >= 0) {
            if (!comes_after(&out[scan], &current)) {
                break;
            }
            out[scan + 1] = out[scan];
            scan -= 1;
        }
        out[scan + 1] = current;
    }
}

int top_k(GameState *state, int k, Enemy *out) {
    Enemy living[MAX_ENEMIES];
    int count = 0;
    collect_alive(state, living, &count);
    if (k < 1 || k > count) {
        return -1;
    }
    rank_enemies(living, count, out);
    return k;
}
