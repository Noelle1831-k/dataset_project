#include "app.h"

void print_state(const World *world) {
    printf("STATE %d %d %d %d %d %d\n", world->turn, world->turn_limit, world->gold,
        world->supply, world->reserve, controlled_count(world));
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        const Sector *sec = &world->sectors[i];
        printf("SECTOR %d %d %d %s\n", sec->id, sec->enemy, sec->own, status_of(sec));
    }
}

void print_sector(const World *world, int sid) {
    if (!in_range(sid, 1, SECTOR_COUNT)) {
        printf("ERR SECTOR\n");
        return;
    }
    const Sector *sec = &world->sectors[sid - 1];
    printf("SECTOR %d %d %d %s %d %d\n", sec->id, sec->enemy, sec->own, status_of(sec),
        power_of(sec), threat_of(sec));
}

void print_query(World *world, const char *kind, int value) {
    if (strcmp(kind, "SECTOR") == 0) {
        print_sector(world, value);
        return;
    }
    if (strcmp(kind, "TOP") == 0) {
        if (!in_range(value, 1, SECTOR_COUNT)) {
            printf("ERR RANGE\n");
            return;
        }
        print_top(world, value);
        return;
    }
    printf("ERR ARGS\n");
}
