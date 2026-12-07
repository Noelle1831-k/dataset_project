#include "app.hpp"

#include <iostream>

static const long long DEFAULT_RANK = 5;

static std::vector<std::string> doInit(Kingdom &kingdom, bool &has, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    long long values[3];
    for (int i = 0; i < 3; i += 1) {
        if (!parsePositive(tokens[i + 1], values[i])) {
            return {"ERR ARG"};
        }
    }
    initKingdom(kingdom, values[0], values[1], values[2]);
    has = true;
    std::string line = "OK INIT gold=" + std::to_string(kingdom.gold);
    line += " food=" + std::to_string(kingdom.food);
    line += " stone=" + std::to_string(kingdom.stone);
    line += " tick=0 buildings=0";
    return {line};
}

static std::vector<std::string> doBuild(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return {"ERR ARG"};
    }
    const std::string &name = tokens[1];
    const std::string &kind = tokens[2];
    if (!isName(name) || !isType(kind)) {
        return {"ERR ARG"};
    }
    if (findBuilding(kingdom, name) >= 0) {
        return {"ERR DUP"};
    }
    if (kingdom.buildings.size() >= static_cast<std::size_t>(MAX_BUILDINGS)) {
        return {"ERR RANGE"};
    }
    const long long *base = costOf(kind);
    if (!canPay(kingdom, base[0], base[1], base[2])) {
        return {"ERR RESOURCE"};
    }
    capture(kingdom, "BUILD");
    std::string error = build(kingdom, name, kind);
    if (!error.empty()) {
        dropLast(kingdom);
        return {"ERR " + error};
    }
    std::string line = "OK BUILD " + name + " " + kind + " level=1 cost=";
    line += std::to_string(base[0]) + "," + std::to_string(base[1]) + ",";
    line += std::to_string(base[2]);
    line += " gold=" + std::to_string(kingdom.gold);
    line += " food=" + std::to_string(kingdom.food);
    line += " stone=" + std::to_string(kingdom.stone);
    return {line};
}

static std::vector<std::string> doUpgrade(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    const std::string &name = tokens[1];
    int index = findBuilding(kingdom, name);
    if (index < 0) {
        return {"ERR MISSING"};
    }
    Building &building = kingdom.buildings[index];
    if (building.level >= MAX_LEVEL) {
        return {"ERR MAXLEVEL"};
    }
    long long gold = 0;
    long long food = 0;
    long long stone = 0;
    upgradeCost(building, gold, food, stone);
    if (!canPay(kingdom, gold, food, stone)) {
        return {"ERR RESOURCE"};
    }
    capture(kingdom, "UPGRADE");
    std::string error = upgrade(kingdom, name);
    if (!error.empty()) {
        dropLast(kingdom);
        return {"ERR " + error};
    }
    std::string line = "OK UPGRADE " + name + " level=" + std::to_string(building.level);
    line += " cost=" + std::to_string(gold) + "," + std::to_string(food) + ",";
    line += std::to_string(stone);
    line += " gold=" + std::to_string(kingdom.gold);
    line += " food=" + std::to_string(kingdom.food);
    line += " stone=" + std::to_string(kingdom.stone);
    return {line};
}

static std::vector<std::string> doDemolish(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    const std::string &name = tokens[1];
    int index = findBuilding(kingdom, name);
    if (index < 0) {
        return {"ERR MISSING"};
    }
    Building building = kingdom.buildings[index];
    long long gold = building.invGold / 2;
    long long food = building.invFood / 2;
    long long stone = building.invStone / 2;
    capture(kingdom, "DEMOLISH");
    std::string error = demolish(kingdom, name);
    if (!error.empty()) {
        dropLast(kingdom);
        return {"ERR " + error};
    }
    std::string line = "OK DEMOLISH " + name + " refund=";
    line += std::to_string(gold) + "," + std::to_string(food) + ",";
    line += std::to_string(stone);
    line += " buildings=" + std::to_string(kingdom.buildings.size());
    return {line};
}

static std::vector<std::string> doTick(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    long long count = 0;
    if (!parsePositive(tokens[1], count)) {
        return {"ERR RANGE"};
    }
    if (count < 1 || count > MAX_TICKS) {
        return {"ERR RANGE"};
    }
    capture(kingdom, "TICK");
    tick(kingdom, count);
    std::string line = "OK TICK n=" + std::to_string(count);
    line += " tick=" + std::to_string(kingdom.tick);
    line += " gold=" + std::to_string(kingdom.gold);
    line += " food=" + std::to_string(kingdom.food);
    line += " stone=" + std::to_string(kingdom.stone);
    line += " prestige=" + std::to_string(kingdom.prestige);
    line += " defense=" + std::to_string(kingdom.defense);
    line += " army=" + std::to_string(kingdom.army);
    return {line};
}

static std::vector<std::string> doUndo(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARG"};
    }
    std::string label;
    if (!undo(kingdom, label)) {
        return {"ERR NOHISTORY"};
    }
    std::string line = "OK UNDO " + label;
    line += " tick=" + std::to_string(kingdom.tick);
    line += " buildings=" + std::to_string(kingdom.buildings.size());
    return {line};
}

static std::vector<std::string> dispatch(Kingdom &kingdom, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "BUILD") {
        return doBuild(kingdom, tokens);
    }
    if (command == "UPGRADE") {
        return doUpgrade(kingdom, tokens);
    }
    if (command == "DEMOLISH") {
        return doDemolish(kingdom, tokens);
    }
    if (command == "TICK") {
        return doTick(kingdom, tokens);
    }
    if (command == "UNDO") {
        return doUndo(kingdom, tokens);
    }
    if (command == "STATE") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        long long score = kingdomScore(kingdom, scoreBuilding);
        return {stateLine(kingdom, score)};
    }
    if (command == "LIST") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return listLines(kingdom, scoreBuilding);
    }
    if (command == "RANK") {
        if (tokens.size() > 2) {
            return {"ERR ARG"};
        }
        long long limit = DEFAULT_RANK;
        if (tokens.size() == 2) {
            if (!parsePositive(tokens[1], limit)) {
                return {"ERR ARG"};
            }
        }
        return rankLines(kingdom, limit, scoreBuilding);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return statsLines(kingdom);
    }
    return {"ERR CMD"};
}

int main(void) {
    Kingdom kingdom;
    bool has = false;
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> messages;
        if (tokens[0] == "INIT") {
            messages = doInit(kingdom, has, tokens);
        } else if (!has) {
            messages.push_back("ERR INIT");
        } else {
            messages = dispatch(kingdom, tokens);
        }
        for (std::size_t i = 0; i < messages.size(); i += 1) {
            out.push_back(messages[i]);
        }
    }
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
