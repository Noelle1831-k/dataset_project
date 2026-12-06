#include "app.h"

static const int TERRAIN_MOD[UNIT_COUNT][3] = {
    {10000, 11000, 10500},
    {10000, 10500, 11500},
    {10000, 8000, 7000},
    {10000, 7000, 6000},
};

const char *do_build(App *app, int building, int count) {
    Kingdom *player = &app->kingdoms[0];
    if (total_buildings(player) + count > 150) {
        return "LIMIT";
    }
    if (!can_afford(player, BUILD_COST[building], count)) {
        return "RESOURCES";
    }
    snapshot(app);
    pay(player, BUILD_COST[building], count);
    player->buildings[building] += count;
    return NULL;
}

const char *do_train(App *app, int unit, int count) {
    Kingdom *player = &app->kingdoms[0];
    if (army_total(player) + count > unit_capacity(player)) {
        return "CAPACITY";
    }
    if (!can_afford(player, UNIT_COST[unit], count)) {
        return "RESOURCES";
    }
    snapshot(app);
    pay(player, UNIT_COST[unit], count);
    player->army[unit] += count;
    return NULL;
}

void do_turn(App *app, int ticks) {
    snapshot(app);
    Kingdom *player = &app->kingdoms[0];
    for (int step = 0; step < ticks; step += 1) {
        player->gold += 3 + player->buildings[2] * 8;
        player->food += 5 + player->buildings[0] * 6;
        player->wood += 2 + player->lands * 3;
        player->stone += 1 + player->buildings[3] * 4;
        int upkeep = (army_total(player) + 9) / 10;
        if (player->food >= upkeep) {
            player->food -= upkeep;
        } else {
            player->food = 0;
            for (int index = 0; index < UNIT_COUNT; index += 1) {
                player->army[index] -= player->army[index] / 20;
            }
        }
        for (int index = 1; index < app->count; index += 1) {
            Kingdom *rival = &app->kingdoms[index];
            if (!rival->vassal) {
                rival->gold += 2 + index;
                rival->army[0] += 1;
            }
        }
        app->tick += 1;
    }
}

static void battle_powers(const Kingdom *target, int unit, int count,
                          int *attacker, int *defender) {
    int mod = TERRAIN_MOD[unit][target->terrain];
    *attacker = count * UNIT_ATK[unit] * mod / 10000;
    int points = army_points(target);
    *defender = points * (10000 + target->buildings[4] * 400) / 10000;
}

const char *do_march(App *app, const char *kid, int unit, int count,
                     MarchResult *outcome) {
    Kingdom *player = &app->kingdoms[0];
    Kingdom *target = find_target(app, kid);
    if (target == NULL) {
        return "TARGET";
    }
    if (count > unit_headcount(player, unit)) {
        return "TROOPS";
    }
    int attacker = 0;
    int defender = 0;
    battle_powers(target, unit, count, &attacker, &defender);
    int den = attacker + defender;
    if (den <= 0) {
        return "TARGET";
    }
    snapshot(app);
    int lost = count * defender / den;
    int defender_lost = 0;
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        int cut = target->army[index] * attacker / den;
        target->army[index] -= cut;
        defender_lost += cut;
    }
    player->army[unit] -= lost;
    outcome->lost = lost;
    outcome->defender_lost = defender_lost;
    if (attacker >= defender) {
        outcome->win = true;
        player->lands += target->lands;
        target->lands = 0;
        target->vassal = true;
        for (int index = 0; index < UNIT_COUNT; index += 1) {
            target->army[index] = 0;
        }
        int loot = target->gold / 2;
        player->gold += loot;
        target->gold -= loot;
        loot = target->food / 2;
        player->food += loot;
        target->food -= loot;
        loot = target->wood / 2;
        player->wood += loot;
        target->wood -= loot;
        loot = target->stone / 2;
        player->stone += loot;
        target->stone -= loot;
    } else {
        outcome->win = false;
    }
    outcome->lands = player->lands;
    return NULL;
}
