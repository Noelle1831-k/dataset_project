#include "app.h"

int total_hp(const Game *game) {
    int total = 0;
    for (int i = 0; i < game->enemy_count; ++i) {
        total = total + game->enemies[i].hp;
    }
    return total;
}

int total_atk(const Game *game) {
    int total = 0;
    for (int i = 0; i < game->enemy_count; ++i) {
        total = total + game->enemies[i].atk;
    }
    return total;
}

int max_threat(const Game *game) {
    int peak = 0;
    for (int i = 0; i < game->enemy_count; ++i) {
        int value = game->enemies[i].hp * game->enemies[i].atk;
        if (value > peak) {
            peak = value;
        }
    }
    return peak;
}

static int compare_ints(const void *first, const void *second) {
    int left = *(const int *)first;
    int right = *(const int *)second;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int median_hp(const Game *game) {
    int values[MAX_ENEMIES];
    int count = game->enemy_count;
    for (int i = 0; i < count; ++i) {
        values[i] = game->enemies[i].hp;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int weapon_total(const Game *game) {
    int total = 0;
    for (int i = 0; i < 3; ++i) {
        total = total + game->weapons[i];
    }
    return total;
}

void print_state(const Game *game, int depth) {
    printf("OK STATE wave=%d max_waves=%d hp=%d atk=%d score=%d coins=%d "
           "enemies=%d mode=%s undo=%d\n",
           game->wave, game->max_waves, game->hp, game->atk, game->score,
           game->coins, game->enemy_count, game_mode(game), depth);
}

void print_stats(const Game *game, int depth) {
    int count = game->enemy_count;
    int hp_total = total_hp(game);
    int atk_total = total_atk(game);
    int mean = 0;
    if (count > 0) {
        mean = hp_total / count;
    }
    printf("OK STATS n=%d total_hp=%d total_atk=%d mean_hp=%d median_hp=%d "
           "max_threat=%d score=%d coins=%d weapons=%d undo=%d\n",
           count, hp_total, atk_total, mean, median_hp(game),
           max_threat(game), game->score, game->coins,
           weapon_total(game), depth);
}
