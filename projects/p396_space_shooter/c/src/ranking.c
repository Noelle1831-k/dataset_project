#include "app.h"

static int compare_enemies(const void *pa, const void *pb) {
    Enemy *a = *(Enemy **)pa;
    Enemy *b = *(Enemy **)pb;
    int ta = threat(a);
    int tb = threat(b);
    if (ta != tb) {
        return ta > tb ? -1 : 1;
    }
    if (a->bounty != b->bounty) {
        return a->bounty > b->bounty ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void handle_rank(Game *game, const Tokens *tokens) {
    if (tokens->overflow || tokens->count != 2) {
        print_err("ARGS");
        return;
    }
    int k = 0;
    bool ok = parse_int(tokens->items[1], &k);
    if (!ok || !in_range(k, 1, 50)) {
        print_err("RANGE");
        return;
    }
    Enemy *rows[MAX_ENEMIES];
    int n = 0;
    int i = 0;
    while (i < game->enemy_count) {
        if (game->enemies[i].alive) {
            rows[n] = &game->enemies[i];
            n += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Enemy *), compare_enemies);
    int shown = n;
    if (k < shown) {
        shown = k;
    }
    printf("OK RANK %d\n", shown);
    i = 0;
    while (i < shown) {
        Enemy *enemy = rows[i];
        printf("%d %s %d\n", i + 1, enemy->id, threat(enemy));
        i += 1;
    }
}
