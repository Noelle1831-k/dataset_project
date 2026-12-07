#include "app.hpp"

int remove_units(Kingdom &k, int casualties) {
    int remaining = casualties;
    int removed = 0;
    for (int index = 0; index < 3; index += 1) {
        if (remaining <= 0) {
            break;
        }
        int *slot = nullptr;
        if (index == 0) {
            slot = &k.infantry;
        } else if (index == 1) {
            slot = &k.archer;
        } else {
            slot = &k.cavalry;
        }
        int available = *slot;
        int take = available < remaining ? available : remaining;
        *slot = available - take;
        remaining -= take;
        removed += take;
    }
    return removed;
}

std::vector<std::string> mutations_build(Kingdom &k, History &h, int kind, int count) {
    int total_gold = BUILD_GOLD[kind] * count;
    int total_wood = BUILD_WOOD[kind] * count;
    if (k.gold < total_gold || k.wood < total_wood) {
        return std::vector<std::string>{"ERR RES"};
    }
    history_push(h, k);
    k.gold -= total_gold;
    k.wood -= total_wood;
    int built = 0;
    if (kind == 0) {
        k.farm += count;
        built = k.farm;
    } else if (kind == 1) {
        k.mine += count;
        built = k.mine;
    } else if (kind == 2) {
        k.barracks += count;
        built = k.barracks;
    } else {
        k.wall += count;
        built = k.wall;
    }
    std::string line = "OK BUILD type=" + std::string(BUILD_NAMES[kind]);
    line += " count=" + std::to_string(built);
    line += " gold=" + std::to_string(k.gold);
    line += " wood=" + std::to_string(k.wood);
    return std::vector<std::string>{line};
}

std::vector<std::string> mutations_train(Kingdom &k, History &h, int unit, int count) {
    int total_gold = UNIT_GOLD[unit] * count;
    int total_food = UNIT_FOOD[unit] * count;
    if (k.gold < total_gold || k.food < total_food) {
        return std::vector<std::string>{"ERR RES"};
    }
    if (army_total(k) + count > army_cap(k)) {
        return std::vector<std::string>{"ERR CAP"};
    }
    history_push(h, k);
    k.gold -= total_gold;
    k.food -= total_food;
    int trained = 0;
    if (unit == 0) {
        k.infantry += count;
        trained = k.infantry;
    } else if (unit == 1) {
        k.archer += count;
        trained = k.archer;
    } else {
        k.cavalry += count;
        trained = k.cavalry;
    }
    std::string line = "OK TRAIN unit=" + std::string(UNIT_NAMES[unit]);
    line += " count=" + std::to_string(trained);
    line += " gold=" + std::to_string(k.gold);
    line += " food=" + std::to_string(k.food);
    return std::vector<std::string>{line};
}

std::vector<std::string> mutations_tick(Kingdom &k, History &h, int ticks) {
    history_push(h, k);
    int step = 0;
    while (step < ticks) {
        k.tick += 1;
        k.gold += 4 * k.mine + 1;
        k.wood += 3 + k.mine;
        k.food += 6 * k.farm;
        int upkeep = (army_total(k) + 3) / 4;
        k.food -= upkeep;
        if (k.food < 0) {
            k.food = 0;
            int lose = (army_total(k) + 9) / 10;
            remove_units(k, lose);
        }
        step += 1;
    }
    std::string line = "OK TICK ticks=" + std::to_string(ticks);
    line += " gold=" + std::to_string(k.gold);
    line += " food=" + std::to_string(k.food);
    line += " wood=" + std::to_string(k.wood);
    line += " army=" + std::to_string(army_total(k));
    return std::vector<std::string>{line};
}

std::vector<std::string> mutations_raid(Kingdom &k, History &h, int target_id) {
    Target *target = find_target(k, target_id);
    if (target == nullptr) {
        return std::vector<std::string>{"ERR ID"};
    }
    if (target->conquered) {
        return std::vector<std::string>{"ERR CONQUERED"};
    }
    if (army_total(k) == 0) {
        return std::vector<std::string>{"ERR ARMY"};
    }
    int power = combat_power(k);
    int defense = target->defense;
    history_push(h, k);
    int casualties = 0;
    std::string result = "loss";
    if (power >= defense) {
        casualties = defense / 5;
        k.gold += target->loot;
        k.food += target->food;
        target->conquered = true;
        result = "win";
    } else {
        casualties = (defense - power) / 3 + 1;
    }
    int removed = remove_units(k, casualties);
    std::string line = "OK RAID target=" + std::to_string(target_id);
    line += " result=" + result;
    line += " casualties=" + std::to_string(removed);
    line += " gold=" + std::to_string(k.gold);
    line += " food=" + std::to_string(k.food);
    return std::vector<std::string>{line};
}
