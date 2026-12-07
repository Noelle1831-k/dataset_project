#include "app.h"

static bool ranks_before(const Alien *left, const Alien *right) {
    if (left->threat != right->threat) {
        return left->threat > right->threat;
    }
    if (left->distance != right->distance) {
        return left->distance < right->distance;
    }
    return strcmp(left->ident, right->ident) < 0;
}

int order_by_id(const Game *game, const Alien **out) {
    int count = active_count(game);
    int index = 0;
    while (index < count) {
        out[index] = &game->aliens[index];
        index += 1;
    }
    int cursor = 1;
    while (cursor < count) {
        const Alien *key = out[cursor];
        int position = cursor - 1;
        while (position >= 0 &&
               strcmp(out[position]->ident, key->ident) > 0) {
            out[position + 1] = out[position];
            position -= 1;
        }
        out[position + 1] = key;
        cursor += 1;
    }
    return count;
}

int rank_top(const Game *game, int limit, const Alien **out) {
    int count = active_count(game);
    int index = 0;
    while (index < count) {
        out[index] = &game->aliens[index];
        index += 1;
    }
    int cursor = 1;
    while (cursor < count) {
        const Alien *key = out[cursor];
        int position = cursor - 1;
        while (position >= 0 && ranks_before(key, out[position])) {
            out[position + 1] = out[position];
            position -= 1;
        }
        out[position + 1] = key;
        cursor += 1;
    }
    if (limit < count) {
        return limit;
    }
    return count;
}

int threat_band(const Alien *alien) {
    if (alien->threat >= 80) {
        return 4;
    }
    if (alien->threat >= 50) {
        return 3;
    }
    if (alien->threat >= 25) {
        return 2;
    }
    return 1;
}

int highest_threat(const Game *game) {
    int best = 0;
    int index = 0;
    while (index < game->active) {
        if (game->aliens[index].threat > best) {
            best = game->aliens[index].threat;
        }
        index += 1;
    }
    return best;
}
