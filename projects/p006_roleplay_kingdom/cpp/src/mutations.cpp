#include "app.hpp"

namespace {

const long long UNIT_GOLD = 5;
const long long UNIT_FOOD = 2;
const long long UNIT_POWER = 2;
const long long RAID_TRIBUTE = 10;
const long long RAID_PROVISION = 5;
const long long RAID_DEFENCE = 2;
const long long ARMY_LIMIT = 500000;
const long long BASE_TAX_GOLD = 10;
const long long BASE_HARVEST_FOOD = 5;

}  // namespace

std::string doInit(State &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    long long values[4];
    for (std::size_t index = 0; index < 4; ++index) {
        std::string code = parseIntCode(args[index], 0, 1000000, values[index]);
        if (!code.empty()) {
            return code;
        }
    }
    resetState(state, values[0], values[1], values[2], values[3]);
    return "OK INIT " + std::to_string(values[0]) + " " + std::to_string(values[1]) +
           " " + std::to_string(values[2]) + " " + std::to_string(values[3]);
}

std::string doBuild(State &state, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &sid = args[0];
    const std::string &kind = args[1];
    if (!validId(sid)) {
        return "ERR BAD_ID";
    }
    if (!validKind(kind)) {
        return "ERR UNKNOWN_KIND";
    }
    long long costs[4];
    for (int index = 2; index < 6; ++index) {
        long long low = index < 5 ? 0 : 1;
        long long high = index < 5 ? 100000 : 10000;
        std::string code = parseIntCode(args[index], low, high, costs[index - 2]);
        if (!code.empty()) {
            return code;
        }
    }
    if (hasStructure(state, sid)) {
        return "ERR DUP_ID";
    }
    if (atCapacity(state)) {
        return "ERR CAPACITY";
    }
    long long goldCost = costs[0];
    long long woodCost = costs[1];
    long long stoneCost = costs[2];
    long long income = costs[3];
    if (state.gold < goldCost || state.wood < woodCost || state.stone < stoneCost) {
        return "ERR INSUFFICIENT_RESOURCES";
    }
    state.gold -= goldCost;
    state.wood -= woodCost;
    state.stone -= stoneCost;
    Structure structure;
    structure.sid = sid;
    structure.kind = kind;
    structure.goldCost = goldCost;
    structure.woodCost = woodCost;
    structure.stoneCost = stoneCost;
    structure.income = income;
    structure.buildTurn = state.turn;
    insertStructure(state, structure);
    Structure *live = findStructure(state, sid);
    long long score = income * 100 + totalCost(*live) * 10 - (state.turn - live->buildTurn);
    return "OK BUILD " + sid + " " + kind + " " + std::to_string(score);
}

std::string doRecruit(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    long long units = 0;
    std::string code = parseIntCode(args[0], 1, 100000, units);
    if (!code.empty()) {
        return code;
    }
    if (state.army + units > ARMY_LIMIT) {
        return "ERR CAPACITY";
    }
    long long goldCost = units * UNIT_GOLD;
    long long foodCost = units * UNIT_FOOD;
    if (state.gold < goldCost || state.food < foodCost) {
        return "ERR INSUFFICIENT_RESOURCES";
    }
    state.gold -= goldCost;
    state.food -= foodCost;
    state.army += units;
    return "OK RECRUIT " + std::to_string(units) + " " + std::to_string(state.army);
}

std::string doRaid(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    long long target = 0;
    std::string code = parseIntCode(args[0], 0, 1000000, target);
    if (!code.empty()) {
        return code;
    }
    long long units = 0;
    code = parseIntCode(args[1], 1, 100000, units);
    if (!code.empty()) {
        return code;
    }
    if (state.army == 0) {
        return "ERR NO_ARMY";
    }
    if (units > state.army) {
        return "ERR INSUFFICIENT_ARMY";
    }
    long long attack = units * UNIT_POWER;
    if (attack >= target) {
        long long losses = target / 4;
        if (losses > state.army) {
            losses = state.army;
        }
        state.army -= losses;
        state.gold += target * RAID_TRIBUTE;
        state.food += target * RAID_PROVISION;
        state.wins += 1;
        state.territories += 1;
        return "OK RAID WIN " + std::to_string(state.gold) + " " +
               std::to_string(state.food) + " " + std::to_string(state.army) + " " +
               std::to_string(state.wins) + " " + std::to_string(state.territories);
    }
    state.army -= units;
    long long tribute = target * RAID_DEFENCE;
    state.gold = state.gold > tribute ? state.gold - tribute : 0;
    return "OK RAID LOSE " + std::to_string(state.gold) + " " +
           std::to_string(state.army) + " " + std::to_string(state.wins) + " " +
           std::to_string(state.territories);
}

void applyIncome(State &state, const Structure &structure) {
    if (structure.kind == "FARM") {
        state.food += structure.income;
    } else if (structure.kind == "MINE") {
        state.gold += structure.income;
    } else if (structure.kind == "LUMBER") {
        state.wood += structure.income;
    } else {
        state.stone += structure.income;
    }
}

std::string doTick(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    long long ticks = 0;
    std::string code = parseIntCode(args[0], 1, 1000, ticks);
    if (!code.empty()) {
        return code;
    }
    long long targetTurn = state.turn + ticks;
    while (state.turn < targetTurn) {
        state.turn += 1;
        state.gold += BASE_TAX_GOLD;
        state.food += BASE_HARVEST_FOOD;
        std::vector<std::string> ids = orderedIds(state);
        for (std::size_t index = 0; index < ids.size(); ++index) {
            Structure *structure = findStructure(state, ids[index]);
            applyIncome(state, *structure);
        }
        long long upkeep = state.army / 2;
        if (state.food >= upkeep) {
            state.food -= upkeep;
        } else {
            long long shortage = upkeep - state.food;
            state.food = 0;
            if (shortage > state.army) {
                shortage = state.army;
            }
            state.army -= shortage;
        }
    }
    return "OK TICK " + std::to_string(state.turn) + " " + std::to_string(state.gold) +
           " " + std::to_string(state.food) + " " + std::to_string(state.wood) + " " +
           std::to_string(state.stone) + " " + std::to_string(state.army);
}
