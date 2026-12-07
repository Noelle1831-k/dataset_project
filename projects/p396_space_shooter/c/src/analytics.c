#include "app.h"

static int compare_ints(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_hp(int *values, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), compare_ints);
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void handle_stats(Game *game, const Tokens *tokens) {
    if (tokens->overflow || tokens->count != 1) {
        print_err("ARGS");
        return;
    }
    int hps[MAX_ENEMIES];
    int count = 0;
    int total = 0;
    int i = 0;
    while (i < game->enemy_count) {
        Enemy *enemy = &game->enemies[i];
        if (enemy->alive) {
            hps[count] = enemy->hp;
            total += enemy->hp;
            count += 1;
        }
        i += 1;
    }
    int mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    int median = median_hp(hps, count);
    int destroyed = game->enemy_count - count;
    printf("OK STATS level=%d alive=%d destroyed=%d shots=%d kills=%d "
           "credits=%d hp=%d maxhp=%d meanhp=%d medhp=%d\n",
           game->level, count, destroyed, game->shots, game->kills,
           game->credits, game->hp, game->max_hp, mean, median);
}
