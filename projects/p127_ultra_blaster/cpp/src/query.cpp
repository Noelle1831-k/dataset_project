#include "app.hpp"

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

bool in_radius(const Enemy &enemy, int cx, int cy, int radius) {
    return chebyshev(enemy.x, enemy.y, cx, cy) <= radius;
}

vector<Hit> scan(State &state, int cx, int cy, int radius) {
    vector<Hit> hits;
    vector<Enemy *> alive = alive_enemies(state);
    for (size_t i = 0; i < alive.size(); i += 1) {
        Enemy *enemy = alive[i];
        int dist = chebyshev(enemy->x, enemy->y, cx, cy);
        if (dist <= radius) {
            hits.push_back(Hit{dist, enemy->id, enemy});
        }
    }
    size_t index = 1;
    while (index < hits.size()) {
        Hit cursor = hits[index];
        size_t pos = index;
        while (pos > 0 && hits[pos - 1].dist > cursor.dist) {
            hits[pos] = hits[pos - 1];
            pos -= 1;
        }
        while (pos > 0 && hits[pos - 1].dist == cursor.dist && hits[pos - 1].id > cursor.id) {
            hits[pos] = hits[pos - 1];
            pos -= 1;
        }
        hits[pos] = cursor;
        index += 1;
    }
    return hits;
}

string op_query(State &state, const vector<string> &args) {
    if (state.width == 0) {
        return fail("NO_INIT");
    }
    if (args.size() != 3) {
        return fail("ARGS");
    }
    int cx = 0;
    int cy = 0;
    int radius = 0;
    bool ok = bounded_uint(args[0], 0, state.width - 1, cx);
    ok = ok && bounded_uint(args[1], 0, state.height - 1, cy);
    ok = ok && bounded_uint(args[2], 0, QUERY_RADIUS_MAX, radius);
    if (!ok) {
        return fail("DOMAIN");
    }
    vector<Hit> hits = scan(state, cx, cy, radius);
    string text = "QUERY " + to_string(hits.size());
    for (size_t i = 0; i < hits.size(); i += 1) {
        const Enemy *enemy = hits[i].enemy;
        text += "\nE " + enemy->id + " " + to_string(enemy->x) + " " + to_string(enemy->y);
        text += " " + to_string(enemy->hp) + " " + to_string(hits[i].dist);
    }
    return text;
}

Enemy *nearest(State &state, int cx, int cy) {
    Enemy *best = nullptr;
    int best_dist = 0;
    vector<Enemy *> alive = alive_enemies(state);
    for (size_t i = 0; i < alive.size(); i += 1) {
        Enemy *enemy = alive[i];
        int dist = chebyshev(enemy->x, enemy->y, cx, cy);
        if (best == nullptr || dist < best_dist) {
            best = enemy;
            best_dist = dist;
        } else if (dist == best_dist && enemy->id < best->id) {
            best = enemy;
        }
    }
    return best;
}
