#include "app.h"

static int listing_compare(const void *first, const void *second) {
    const Enemy *left = (const Enemy *)first;
    const Enemy *right = (const Enemy *)second;
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int collect_enemies(const Game *game, int wave, Enemy *out, int limit) {
    int found = 0;
    for (int i = 0; i < game->enemy_count; ++i) {
        if (wave > 0 && game->enemies[i].wave != wave) {
            continue;
        }
        if (found < limit) {
            out[found] = game->enemies[i];
        }
        found += 1;
    }
    return found;
}

void order_for_listing(Enemy *units, int count) {
    qsort(units, (size_t)count, sizeof(Enemy), listing_compare);
}

const char *list_enemies(const Game *game, const Tokens *tokens) {
    if (tokens->count != 2) {
        return "ARG";
    }
    const char *scope = tokens->items[1];
    int wave = 0;
    if (strcmp(scope, "ALL") != 0) {
        if (!parse_int(scope, &wave)) {
            return "ARG";
        }
        if (!in_range(wave, 1, game->max_waves)) {
            return "RANGE";
        }
    }
    Enemy chosen[MAX_ENEMIES];
    int count = collect_enemies(game, wave, chosen, MAX_ENEMIES);
    order_for_listing(chosen, count);
    printf("OK LIST scope=%s count=%d\n", scope, count);
    for (int i = 0; i < count; ++i) {
        printf("ENEMY id=%s type=%s hp=%d max_hp=%d atk=%d wave=%d\n",
               chosen[i].id, chosen[i].type, chosen[i].hp,
               chosen[i].max_hp, chosen[i].atk, chosen[i].wave);
    }
    return NULL;
}
