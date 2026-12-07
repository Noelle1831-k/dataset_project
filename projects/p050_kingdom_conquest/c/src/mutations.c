#include "app.h"

static int building_count(const Kingdom *k, int kind) {
    if (kind == 0) {
        return k->farm;
    }
    if (kind == 1) {
        return k->mine;
    }
    if (kind == 2) {
        return k->barracks;
    }
    return k->wall;
}

static int unit_count(const Kingdom *k, int unit) {
    if (unit == 0) {
        return k->infantry;
    }
    if (unit == 1) {
        return k->archer;
    }
    return k->cavalry;
}

void mutation_build(Kingdom *k, History *h, int kind, int count) {
    int unit_gold;
    int unit_wood;
    int total_gold;
    int total_wood;
    build_cost(kind, &unit_gold, &unit_wood);
    total_gold = unit_gold * count;
    total_wood = unit_wood * count;
    if (k->gold < total_gold || k->wood < total_wood) {
        printf("ERR RES\n");
        return;
    }
    history_push(h, k);
    k->gold -= total_gold;
    k->wood -= total_wood;
    if (kind == 0) {
        k->farm += count;
    } else if (kind == 1) {
        k->mine += count;
    } else if (kind == 2) {
        k->barracks += count;
    } else {
        k->wall += count;
    }
    printf("OK BUILD type=%s count=%d gold=%d wood=%d\n",
           build_name(kind), building_count(k, kind), k->gold, k->wood);
}

void mutation_train(Kingdom *k, History *h, int unit, int count) {
    int unit_gold;
    int unit_food;
    int total_gold;
    int total_food;
    unit_cost(unit, &unit_gold, &unit_food);
    total_gold = unit_gold * count;
    total_food = unit_food * count;
    if (k->gold < total_gold || k->food < total_food) {
        printf("ERR RES\n");
        return;
    }
    if (army_total(k) + count > army_cap(k)) {
        printf("ERR CAP\n");
        return;
    }
    history_push(h, k);
    k->gold -= total_gold;
    k->food -= total_food;
    if (unit == 0) {
        k->infantry += count;
    } else if (unit == 1) {
        k->archer += count;
    } else {
        k->cavalry += count;
    }
    printf("OK TRAIN unit=%s count=%d gold=%d food=%d\n",
           unit_name(unit), unit_count(k, unit), k->gold, k->food);
}

int remove_units(Kingdom *k, int casualties) {
    int remaining = casualties;
    int removed = 0;
    int available;
    int take;
    while (remaining > 0 && removed < casualties) {
        if (remaining <= 0) {
            break;
        }
        available = k->infantry;
        if (available > 0) {
            take = available < remaining ? available : remaining;
            k->infantry -= take;
            remaining -= take;
            removed += take;
            continue;
        }
        available = k->archer;
        if (available > 0) {
            take = available < remaining ? available : remaining;
            k->archer -= take;
            remaining -= take;
            removed += take;
            continue;
        }
        available = k->cavalry;
        if (available > 0) {
            take = available < remaining ? available : remaining;
            k->cavalry -= take;
            remaining -= take;
            removed += take;
            continue;
        }
        break;
    }
    return removed;
}

void mutation_tick(Kingdom *k, History *h, int ticks) {
    int step = 0;
    int upkeep;
    int lose;
    history_push(h, k);
    while (step < ticks) {
        k->tick += 1;
        k->gold += 4 * k->mine + 1;
        k->wood += 3 + k->mine;
        k->food += 6 * k->farm;
        upkeep = (army_total(k) + 3) / 4;
        k->food -= upkeep;
        if (k->food < 0) {
            k->food = 0;
            lose = (army_total(k) + 9) / 10;
            remove_units(k, lose);
        }
        step += 1;
    }
    printf("OK TICK ticks=%d gold=%d food=%d wood=%d army=%d\n",
           ticks, k->gold, k->food, k->wood, army_total(k));
}

void mutation_raid(Kingdom *k, History *h, int target_id) {
    Target *target = find_target(k, target_id);
    int power;
    int defense;
    int casualties;
    int removed;
    const char *result;
    if (target == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (target->conquered) {
        printf("ERR CONQUERED\n");
        return;
    }
    if (army_total(k) == 0) {
        printf("ERR ARMY\n");
        return;
    }
    power = combat_power(k);
    defense = target->defense;
    history_push(h, k);
    if (power >= defense) {
        casualties = defense / 5;
        k->gold += target->loot;
        k->food += target->food;
        target->conquered = 1;
        result = "win";
    } else {
        casualties = (defense - power) / 3 + 1;
        result = "loss";
    }
    removed = remove_units(k, casualties);
    printf("OK RAID target=%d result=%s casualties=%d gold=%d food=%d\n",
           target_id, result, removed, k->gold, k->food);
}
