#include "app.h"

void cmd_recruit(World *world, int n) {
    if (!in_range(n, 1, 10000)) {
        printf("ERR RANGE\n");
        return;
    }
    int cost_gold = n * 5;
    int cost_supply = n * 2;
    if (cost_gold > world->gold) {
        printf("ERR GOLD\n");
        return;
    }
    if (cost_supply > world->supply) {
        printf("ERR SUPPLY\n");
        return;
    }
    history_record(world);
    world->gold -= cost_gold;
    world->supply -= cost_supply;
    world->reserve += n;
    printf("OK RECRUIT %d %d %d %d\n", n, world->reserve, world->gold, world->supply);
}

void cmd_deploy(World *world, int sid, int troops) {
    if (!in_range(sid, 1, SECTOR_COUNT)) {
        printf("ERR SECTOR\n");
        return;
    }
    Sector *sec = sector_at(world, sid);
    if (sec == NULL) {
        printf("ERR SECTOR\n");
        return;
    }
    if (!in_range(troops, 1, 10000)) {
        printf("ERR RANGE\n");
        return;
    }
    if (troops > world->reserve) {
        printf("ERR RESERVE\n");
        return;
    }
    history_record(world);
    sec->own += troops;
    world->reserve -= troops;
    printf("OK DEPLOY %d %d %d %d\n", sid, troops, sec->own, world->reserve);
}

void resolve_sector(Sector *sec) {
    if (sec->own <= 0) {
        if (sec->enemy > 0) {
            sec->enemy = clamp_int(sec->enemy + 4, 0, MAX_ENEMY);
        }
        return;
    }
    if (sec->enemy <= 0) {
        return;
    }
    int loss_own = (sec->enemy + 3) / 4;
    int loss_enemy = (sec->own * 2 + 2) / 3;
    if (loss_own > sec->own) {
        loss_own = sec->own;
    }
    if (loss_enemy > sec->enemy) {
        loss_enemy = sec->enemy;
    }
    sec->own -= loss_own;
    sec->enemy -= loss_enemy;
}

void apply_upkeep(World *world) {
    int need = (total_own(world) + 9) / 10;
    if (need > world->supply) {
        world->supply = 0;
        for (int i = 0; i < SECTOR_COUNT; ++i) {
            if (world->sectors[i].own > 0) {
                world->sectors[i].own -= 1;
            }
        }
        return;
    }
    world->supply -= need;
}

void cmd_step(World *world) {
    if (world->turn >= world->turn_limit) {
        printf("ERR NO_TURNS\n");
        return;
    }
    history_record(world);
    world->turn += 1;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        resolve_sector(&world->sectors[i]);
    }
    apply_upkeep(world);
    int controlled = controlled_count(world);
    world->gold = clamp_int(world->gold + controlled * 15, 0, MAX_GOLD);
    printf("OK STEP %d %d %d %d %d %d\n", world->turn, controlled, world->reserve,
        world->gold, world->supply, total_own(world));
}
