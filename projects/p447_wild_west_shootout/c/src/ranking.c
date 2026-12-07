#include "app.h"

static int fighter_before(const Fighter *left, const Fighter *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->power != right->power) {
        return left->power > right->power;
    }
    return left->id < right->id;
}

int rank_collect(const Game *game, int limit, const char *role, const Fighter *rows[], int cap) {
    int total = query_filtered(game, role, rows, cap);
    int index = 0;
    for (index = 1; index < total; index += 1) {
        const Fighter *key = rows[index];
        int position = index - 1;
        while (position >= 0 && fighter_before(key, rows[position])) {
            rows[position + 1] = rows[position];
            position -= 1;
        }
        rows[position + 1] = key;
    }
    if (total > limit) {
        total = limit;
    }
    return total;
}

void rank_render(const Game *game, int limit, const char *role, char *out, int cap) {
    const Fighter *rows[MAX_FIGHTERS];
    int total = rank_collect(game, limit, role, rows, MAX_FIGHTERS);
    int used = snprintf(out, (size_t)cap, "RANK %d", total);
    int index = 0;
    for (index = 0; index < total; index += 1) {
        if (used < 0 || used >= cap) {
            break;
        }
        int wrote = snprintf(out + used, (size_t)(cap - used), "\n%d %d %s %d %d %d %d",
                             index + 1, rows[index]->id, rows[index]->role,
                             rows[index]->score, rows[index]->hp,
                             rows[index]->ammo, rows[index]->power);
        if (wrote < 0) {
            break;
        }
        used += wrote;
    }
}
