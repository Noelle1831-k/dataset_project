#include "app.h"

int mutation_build(Town *town, int id, const char *type_key, int slot) {
    if (id <= 0 || id > 999999) {
        return ERR_ARG;
    }
    if (type_index(type_key) < 0) {
        return ERR_TYPE;
    }
    if (slot < 1 || slot > MAX_SLOTS) {
        return ERR_SLOT;
    }
    if (find_by_id(town, id) != NULL || find_by_slot(town, slot) != NULL) {
        return ERR_DUP;
    }
    const TypeInfo *info = type_by_name(type_key);
    Cost cost;
    cost.gold = info->gold;
    cost.wood = info->wood;
    cost.mana = info->mana;
    if (!can_afford(town, cost)) {
        return ERR_RESOURCE;
    }
    town->gold -= cost.gold;
    town->wood -= cost.wood;
    town->mana -= cost.mana;
    int position = town->count;
    while (position > 0 && town->buildings[position - 1].id > id) {
        town->buildings[position] = town->buildings[position - 1];
        position -= 1;
    }
    Building *item = &town->buildings[position];
    item->id = id;
    item->type = type_index(type_key);
    item->slot = slot;
    item->level = 1;
    town->count += 1;
    return ERR_OK;
}

int mutation_upgrade(Town *town, int id) {
    Building *item = find_by_id(town, id);
    if (item == NULL) {
        return ERR_NOTFOUND;
    }
    if (item->level >= MAX_LEVEL) {
        return ERR_MAXLEVEL;
    }
    const TypeInfo *info = type_by_index(item->type);
    Cost cost = scale_cost(info, item->level + 1);
    if (!can_afford(town, cost)) {
        return ERR_RESOURCE;
    }
    town->gold -= cost.gold;
    town->wood -= cost.wood;
    town->mana -= cost.mana;
    item->level += 1;
    return ERR_OK;
}

DemolishResult mutation_demolish(Town *town, int id) {
    DemolishResult result;
    Building *item = find_by_id(town, id);
    if (item == NULL) {
        result.code = ERR_NOTFOUND;
        result.refund = 0;
        return result;
    }
    Cost spent = total_spent(item);
    int refund_gold = spent.gold / 2;
    int refund_wood = spent.wood / 2;
    int refund_mana = spent.mana / 2;
    int index = 0;
    while (index < town->count) {
        if (town->buildings[index].id == id) {
            break;
        }
        index += 1;
    }
    while (index + 1 < town->count) {
        town->buildings[index] = town->buildings[index + 1];
        index += 1;
    }
    town->count -= 1;
    town->gold += refund_gold;
    town->wood += refund_wood;
    town->mana += refund_mana;
    result.code = ERR_OK;
    result.refund = refund_gold + refund_wood + refund_mana;
    return result;
}

TickResult mutation_tick(Town *town, int turns) {
    TickResult result;
    if (turns <= 0 || turns > 1000) {
        result.code = ERR_ARG;
        return result;
    }
    if (town->turn + turns > town->max_turn) {
        result.code = ERR_LIMIT;
        return result;
    }
    Town trial = town_clone(town);
    int step = 0;
    while (step < turns) {
        trial.happiness = analytics_happiness(&trial);
        if (trial.happiness >= 60 &&
            trial.population < town_capacity(&trial)) {
            trial.population += 1;
        } else if (trial.happiness < 40 && trial.population > 1) {
            trial.population -= 1;
        }
        trial.happiness = analytics_happiness(&trial);
        int upkeep = 0;
        int gross_gold = 0;
        int gross_mana = 0;
        int index = 0;
        while (index < trial.count) {
            const TypeInfo *info = type_by_index(trial.buildings[index].type);
            upkeep += trial.buildings[index].level;
            gross_gold += info->out_gold * trial.buildings[index].level;
            gross_mana += info->out_mana * trial.buildings[index].level;
            index += 1;
        }
        if (trial.wood < upkeep) {
            result.code = ERR_RESOURCE;
            return result;
        }
        int multiplier = 50 + trial.happiness;
        trial.gold += gross_gold * multiplier / 100;
        trial.mana += gross_mana;
        trial.wood -= upkeep;
        trial.turn += 1;
        if (trial.population > trial.peak_pop) {
            trial.peak_pop = trial.population;
        }
        step += 1;
    }
    *town = trial;
    result.code = ERR_OK;
    result.town = trial;
    return result;
}
