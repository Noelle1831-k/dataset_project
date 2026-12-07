#include "app.hpp"

#include <algorithm>

static long long distributeLosses(GameState &state, int sector, long long lossTotal) {
    std::vector<Unit *> units = sectorUnits(state, sector);
    std::sort(units.begin(), units.end(), [](Unit *left, Unit *right) {
        return left->id < right->id;
    });
    long long totalTroops = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        totalTroops += units[i]->troops;
    }
    std::vector<long long> losses(units.size(), 0);
    long long allocated = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        losses[i] = lossTotal * units[i]->troops / totalTroops;
        allocated += losses[i];
    }
    long long remainder = lossTotal - allocated;
    std::size_t index = 0;
    while (remainder > 0) {
        std::size_t pos = index % units.size();
        if (losses[pos] < units[pos]->troops) {
            losses[pos] += 1;
            remainder -= 1;
        }
        index += 1;
    }
    long long actual = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        units[i]->troops -= static_cast<int>(losses[i]);
        actual += losses[i];
        if (units[i]->troops <= 0) {
            units[i]->troops = 0;
            units[i]->active = false;
        }
    }
    return actual;
}

std::string initGame(GameState &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("E_ARGS");
    }
    long long gold = 0;
    long long supply = 0;
    long long morale = 0;
    if (!parseInteger(args[0], 0, 1000000, gold) ||
        !parseInteger(args[1], 0, 1000000, supply) ||
        !parseInteger(args[2], 0, 100, morale)) {
        return fail("E_ARGS");
    }
    state = newState();
    state.initialized = true;
    state.gold = gold;
    state.supply = supply;
    state.morale = static_cast<int>(morale);
    return "OK INIT " + std::to_string(gold) + " " + std::to_string(supply) + " " +
        std::to_string(morale);
}

std::string recruit(GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        return fail("E_STATE");
    }
    if (args.size() != 6) {
        return fail("E_ARGS");
    }
    long long attack = 0;
    long long defense = 0;
    long long troops = 0;
    int sector = 0;
    if (!parseId(args[0]) || !parseKind(args[1]) ||
        !parseInteger(args[2], 1, 100, attack) ||
        !parseInteger(args[3], 1, 100, defense) ||
        !parseInteger(args[4], 1, 10000, troops) ||
        !parseSector(args[5], sector)) {
        return fail("E_ARGS");
    }
    if (findUnit(state, args[0]) != nullptr) {
        return fail("E_DUP");
    }
    long long goldCost = 50 + attack * 4 + defense * 3 + troops / 10;
    long long supplyCost = 20 + troops / 20;
    if (state.gold < goldCost) {
        return fail("E_GOLD");
    }
    if (state.supply < supplyCost) {
        return fail("E_SUPPLY");
    }
    pushSnapshot(state);
    state.gold -= goldCost;
    state.supply -= supplyCost;
    state.turn += 1;
    Unit unit;
    unit.id = args[0];
    unit.kind = args[1];
    unit.attack = static_cast<int>(attack);
    unit.defense = static_cast<int>(defense);
    unit.troops = static_cast<int>(troops);
    unit.sector = sector;
    unit.active = true;
    state.units[unit.id] = unit;
    return "OK RECRUIT " + unit.id + " " + std::to_string(goldCost) + " " +
        std::to_string(supplyCost) + " " + std::to_string(state.gold) + " " +
        std::to_string(state.supply);
}

std::string moveUnit(GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        return fail("E_STATE");
    }
    if (args.size() != 2) {
        return fail("E_ARGS");
    }
    int sector = 0;
    if (!parseId(args[0]) || !parseSector(args[1], sector)) {
        return fail("E_ARGS");
    }
    Unit *unit = findUnit(state, args[0]);
    if (unit == nullptr) {
        return fail("E_NOID");
    }
    if (!unit->active || unit->troops <= 0) {
        return fail("E_INACTIVE");
    }
    int distance = sector > unit->sector ? sector - unit->sector : unit->sector - sector;
    if (distance == 0) {
        return "OK MOVE " + args[0] + " " + std::to_string(sector) + " 0";
    }
    long long cost = distance * (1 + unit->troops / 500);
    if (state.supply < cost) {
        return fail("E_SUPPLY");
    }
    pushSnapshot(state);
    state.supply -= cost;
    state.turn += 1;
    unit->sector = sector;
    return "OK MOVE " + args[0] + " " + std::to_string(sector) + " " +
        std::to_string(cost) + " " + std::to_string(state.supply);
}

std::string engage(GameState &state, const std::vector<std::string> &args) {
    if (!state.initialized) {
        return fail("E_STATE");
    }
    if (args.size() != 2) {
        return fail("E_ARGS");
    }
    int sector = 0;
    long long enemy = 0;
    if (!parseSector(args[0], sector) ||
        !parseInteger(args[1], 1, 1000000000, enemy)) {
        return fail("E_ARGS");
    }
    std::vector<Unit *> units = sectorUnits(state, sector);
    if (units.empty()) {
        return fail("E_NOARMY");
    }
    long long power = armyPower(state, sector);
    long long sectorTroops = 0;
    for (std::size_t i = 0; i < units.size(); ++i) {
        sectorTroops += units[i]->troops;
    }
    pushSnapshot(state);
    state.battles += 1;
    if (power >= enemy) {
        long long lossTotal = enemy * 100 / (power + 100);
        if (lossTotal > sectorTroops) {
            lossTotal = sectorTroops;
        }
        long long actual = distributeLosses(state, sector, lossTotal);
        state.gold += enemy / 3 + 10;
        state.supply += enemy / 5 + 5;
        state.morale += 6;
        if (state.morale > 100) {
            state.morale = 100;
        }
        state.wins += 1;
        state.turn += 1;
        return "RESULT VICTORY " + std::to_string(sector) + " " +
            std::to_string(power) + " " + std::to_string(enemy) + " " +
            std::to_string(actual) + " " + std::to_string(state.gold) + " " +
            std::to_string(state.supply) + " " + std::to_string(state.morale);
    }
    long long gap = enemy - power;
    long long lossTotal = sectorTroops * (gap + enemy) / (enemy * 4 + 1);
    if (lossTotal > sectorTroops) {
        lossTotal = sectorTroops;
    }
    long long actual = distributeLosses(state, sector, lossTotal);
    state.morale -= 8;
    if (state.morale < 0) {
        state.morale = 0;
    }
    state.losses += 1;
    state.turn += 1;
    return "RESULT DEFEAT " + std::to_string(sector) + " " +
        std::to_string(power) + " " + std::to_string(enemy) + " " +
        std::to_string(actual) + " " + std::to_string(state.gold) + " " +
        std::to_string(state.supply) + " " + std::to_string(state.morale);
}
