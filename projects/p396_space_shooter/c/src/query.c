#include "app.h"

static int compare_ids(const void *pa, const void *pb) {
    Enemy *a = *(Enemy **)pa;
    Enemy *b = *(Enemy **)pb;
    return strcmp(a->id, b->id);
}

void handle_list(Game *game, const Tokens *tokens) {
    if (tokens->overflow || tokens->count != 2) {
        print_err("ARGS");
        return;
    }
    const char *wanted = tokens->items[1];
    int kind = -1;
    if (strcmp(wanted, "ALL") != 0) {
        kind = kind_index(wanted);
        if (kind < 0) {
            print_err("KIND");
            return;
        }
    }
    Enemy *rows[MAX_ENEMIES];
    int n = 0;
    int i = 0;
    while (i < game->enemy_count) {
        Enemy *enemy = &game->enemies[i];
        if (enemy->alive && (kind < 0 || enemy->kind == kind)) {
            rows[n] = enemy;
            n += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Enemy *), compare_ids);
    printf("OK LIST %d\n", n);
    i = 0;
    while (i < n) {
        Enemy *enemy = rows[i];
        printf("%s %s %d %d %d %d\n", enemy->id, KIND_NAMES[enemy->kind],
               enemy->x, enemy->y, enemy->hp, enemy->bounty);
        i += 1;
    }
}

void handle_state(Game *game, History *history, const Tokens *tokens) {
    if (tokens->overflow || tokens->count != 1) {
        print_err("ARGS");
        return;
    }
    printf("OK STATE level=%d hp=%d maxhp=%d weapon=%d shield=%d engine=%d "
           "credits=%d kills=%d alive=%d depth=%d\n",
           game->level, game->hp, game->max_hp, game->weapon, game->shield,
           game->engine, game->credits, game->kills, alive_count(game),
           history_depth(history));
}
