#include "app.h"

int mean_distance(const Game *game) {
    if (game->active == 0) {
        return 0;
    }
    int total = 0;
    int index = 0;
    while (index < game->active) {
        total += game->aliens[index].distance;
        index += 1;
    }
    return total / game->active;
}

int median_distance(const Game *game) {
    if (game->active == 0) {
        return 0;
    }
    int values[MAX_ALIENS];
    int index = 0;
    while (index < game->active) {
        values[index] = game->aliens[index].distance;
        index += 1;
    }
    int cursor = 1;
    while (cursor < game->active) {
        int key = values[cursor];
        int position = cursor - 1;
        while (position >= 0 && values[position] > key) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = key;
        cursor += 1;
    }
    int middle = game->active / 2;
    if (game->active % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void build_stats(const Game *game, char *out, size_t out_size) {
    int active = active_count(game);
    int mean = mean_distance(game);
    int median = median_distance(game);
    snprintf(out, out_size,
             "STATS active=%d kills=%d breaches=%d base=%d energy=%d "
             "ammo=%d score=%d mean=%d median=%d",
             active, game->kills, game->breaches, game->base, game->energy,
             game->ammo, game->score, mean, median);
}
