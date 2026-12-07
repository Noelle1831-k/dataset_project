#include "app.h"

static int median_enemy(const World *world) {
    int values[SECTOR_COUNT];
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        values[i] = world->sectors[i].enemy;
    }
    for (int i = 1; i < SECTOR_COUNT; ++i) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    return values[SECTOR_COUNT / 2];
}

static int max_own(const World *world) {
    int best = 0;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        if (world->sectors[i].own > best) {
            best = world->sectors[i].own;
        }
    }
    return best;
}

static int min_enemy(const World *world) {
    int best = world->sectors[0].enemy;
    for (int i = 1; i < SECTOR_COUNT; ++i) {
        if (world->sectors[i].enemy < best) {
            best = world->sectors[i].enemy;
        }
    }
    return best;
}

void print_stats(const World *world) {
    int own = total_own(world);
    int enemy = total_enemy(world);
    int controlled = controlled_count(world);
    int avg_enemy = enemy / SECTOR_COUNT;
    int score = controlled * 100 + own * 2 + world->reserve - enemy;
    printf("STATS %d %d %d %d %d %d %d\n", own, enemy, controlled, world->reserve,
        avg_enemy, median_enemy(world), score);
    printf("STATS2 %d %d %d\n", max_own(world), min_enemy(world), controlled * 2000);
}
