#include "app.h"

int median(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    for (int right = 1; right < count; right++) {
        int cursor = right;
        while (cursor > 0 && values[cursor] < values[cursor - 1]) {
            int swap = values[cursor];
            values[cursor] = values[cursor - 1];
            values[cursor - 1] = swap;
            cursor--;
        }
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void global_stats(char *out, size_t capacity, Game *game) {
    int troops = 0;
    int income = 0;
    int gold = 0;
    int strengths[REGION_COUNT];
    for (int index = 0; index < REGION_COUNT; index++) {
        troops += game->regions[index].troops;
        income += game->regions[index].income;
        strengths[index] = game->regions[index].troops;
    }
    for (int index = 0; index < OWNER_COUNT; index++) {
        gold += game->factions[index].gold;
    }
    int strongest = 0;
    for (int index = 1; index < REGION_COUNT; index++) {
        if (game->regions[index].troops > game->regions[strongest].troops ||
            (game->regions[index].troops == game->regions[strongest].troops &&
             game->regions[index].id < game->regions[strongest].id)) {
            strongest = index;
        }
    }
    char owned[96];
    size_t used = 0;
    owned[0] = '\0';
    for (int index = 0; index < OWNER_COUNT; index++) {
        int wrote = snprintf(owned + used, sizeof(owned) - used, index == 0 ? "%s:%d" : ",%s:%d",
                             game->factions[index].name, game->factions[index].territories);
        if (wrote < 0 || (size_t)wrote >= sizeof(owned) - used) {
            break;
        }
        used += (size_t)wrote;
    }
    snprintf(out, capacity, "STATS turn=%d regions=%d owned=%s troops_total=%d income_total=%d gold_total=%d median_troops=%d strongest=%s",
             game->turn, REGION_COUNT, owned, troops, income, gold, median(strengths, REGION_COUNT),
             game->regions[strongest].name);
}

void evaluation_line(char *out, size_t capacity, Game *game, const char *owner) {
    score_line(out, capacity, game, owner);
}
