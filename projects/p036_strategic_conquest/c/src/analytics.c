#include "app.h"

void terrain_histogram(const Game *game, int counts[5], int troop_sums[5]) {
    for (int i = 0; i < 5; ++i) {
        counts[i] = 0;
        troop_sums[i] = 0;
    }
    for (int i = 0; i < game->count; ++i) {
        const Territory *terr = &game->territories[i];
        int code = terr->terrain;
        if (code < 0 || code > 4) {
            code = 0;
        }
        counts[code] += 1;
        troop_sums[code] += terr->troops;
    }
}

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_of(int values[], int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    return values[(count - 1) / 2];
}

void cmd_stats(Game *game, char *args[], int argc) {
    (void)args;
    if (argc != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    Census info = census(game);
    int values[MAX_TERRITORIES];
    for (int i = 0; i < game->count; ++i) {
        values[i] = game->territories[i].troops;
    }
    int total = 0;
    int low = values[0];
    int high = values[0];
    for (int i = 0; i < game->count; ++i) {
        total += values[i];
        if (values[i] < low) {
            low = values[i];
        }
        if (values[i] > high) {
            high = values[i];
        }
    }
    int average = total / game->count;
    int median = median_of(values, game->count);
    long long gold = 0;
    for (int i = 0; i < game->empire_count; ++i) {
        gold += game->empires[i].gold;
    }
    int counts[5];
    int troop_sums[5];
    terrain_histogram(game, counts, troop_sums);
    printf("STATS terr=%d owned=%d neutral=%d water=%d troops=%d avg=%d median=%d min=%d "
           "max=%d gold=%lld\n", game->count, info.owned, info.neutral, info.water, total,
           average, median, low, high, gold);
    for (int code = 0; code < 5; ++code) {
        printf("TERRAIN %s %d %d\n", terrain_name(code), counts[code], troop_sums[code]);
    }
}
