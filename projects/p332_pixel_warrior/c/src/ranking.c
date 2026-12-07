#include "app.h"

int threat_of(const Enemy *enemy) {
    return enemy->hp * enemy->atk;
}

bool rank_before(const Enemy *left, const Enemy *right) {
    int left_threat = threat_of(left);
    int right_threat = threat_of(right);
    if (left_threat != right_threat) {
        return left_threat > right_threat;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp;
    }
    return strcmp(left->id, right->id) < 0;
}

static int rank_compare(const void *first, const void *second) {
    const Enemy *left = (const Enemy *)first;
    const Enemy *right = (const Enemy *)second;
    int left_threat = threat_of(left);
    int right_threat = threat_of(right);
    if (left_threat != right_threat) {
        return left_threat > right_threat ? -1 : 1;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

const char *top_enemies(const Game *game, const Tokens *tokens) {
    if (tokens->count != 2) {
        return "ARG";
    }
    int k = 0;
    if (!parse_int(tokens->items[1], &k)) {
        return "ARG";
    }
    if (!in_range(k, 1, 200)) {
        return "RANGE";
    }
    Enemy pool[MAX_ENEMIES];
    int count = game->enemy_count;
    memcpy(pool, game->enemies, sizeof(Enemy) * (size_t)count);
    qsort(pool, (size_t)count, sizeof(Enemy), rank_compare);
    int wanted = k < count ? k : count;
    printf("OK TOP k=%d n=%d\n", k, wanted);
    for (int i = 0; i < wanted; ++i) {
        printf("R %d id=%s threat=%d hp=%d atk=%d\n",
               i + 1, pool[i].id, threat_of(&pool[i]), pool[i].hp, pool[i].atk);
    }
    return NULL;
}
