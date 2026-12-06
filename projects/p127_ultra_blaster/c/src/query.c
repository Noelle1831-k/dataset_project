#include "app.h"

typedef struct Hit {
    int dist;
    int index;
} Hit;

int chebyshev(int ax, int ay, int bx, int by) {
    int dx = ax - bx;
    if (dx < 0) {
        dx = -dx;
    }
    int dy = ay - by;
    if (dy < 0) {
        dy = -dy;
    }
    if (dx > dy) {
        return dx;
    }
    return dy;
}

void op_query(State *state, const Tokens *args, char *out) {
    if (state->width == 0) {
        fail_text(out, "NO_INIT");
        return;
    }
    if (args->count != 3) {
        fail_text(out, "ARGS");
        return;
    }
    int cx = 0;
    int cy = 0;
    int radius = 0;
    int ok = bounded_uint(args->items[0], 0, state->width - 1, &cx);
    ok = ok && bounded_uint(args->items[1], 0, state->height - 1, &cy);
    ok = ok && bounded_uint(args->items[2], 0, QUERY_RADIUS_MAX, &radius);
    if (!ok) {
        fail_text(out, "DOMAIN");
        return;
    }
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    Hit hits[MAX_ENEMIES];
    int hit_count = 0;
    int i = 0;
    while (i < alive_n) {
        Enemy *enemy = &state->enemies[alive_idx[i]];
        int dist = chebyshev(enemy->x, enemy->y, cx, cy);
        if (dist <= radius) {
            hits[hit_count].dist = dist;
            hits[hit_count].index = alive_idx[i];
            hit_count += 1;
        }
        i += 1;
    }
    int index = 1;
    while (index < hit_count) {
        Hit cursor = hits[index];
        int pos = index;
        while (pos > 0 && hits[pos - 1].dist > cursor.dist) {
            hits[pos] = hits[pos - 1];
            pos -= 1;
        }
        while (pos > 0 && hits[pos - 1].dist == cursor.dist) {
            Enemy *left = &state->enemies[hits[pos - 1].index];
            Enemy *right = &state->enemies[cursor.index];
            if (strcmp(left->id, right->id) <= 0) {
                break;
            }
            hits[pos] = hits[pos - 1];
            pos -= 1;
        }
        hits[pos] = cursor;
        index += 1;
    }
    append_text(out, "QUERY ");
    append_int(out, hit_count);
    i = 0;
    while (i < hit_count) {
        Enemy *enemy = &state->enemies[hits[i].index];
        append_text(out, "\nE ");
        append_text(out, enemy->id);
        append_text(out, " ");
        append_int(out, enemy->x);
        append_text(out, " ");
        append_int(out, enemy->y);
        append_text(out, " ");
        append_int(out, enemy->hp);
        append_text(out, " ");
        append_int(out, hits[i].dist);
        i += 1;
    }
}

int nearest_index(State *state, int cx, int cy) {
    int best = -1;
    int best_dist = 0;
    int alive_idx[MAX_ENEMIES];
    int alive_n = alive_indices(state, alive_idx);
    int i = 0;
    while (i < alive_n) {
        Enemy *enemy = &state->enemies[alive_idx[i]];
        int dist = chebyshev(enemy->x, enemy->y, cx, cy);
        if (best < 0 || dist < best_dist) {
            best = alive_idx[i];
            best_dist = dist;
        } else if (dist == best_dist && strcmp(enemy->id, state->enemies[best].id) < 0) {
            best = alive_idx[i];
        }
        i += 1;
    }
    return best;
}
