#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::found(const string &kid, const string &house, i64 gold, i64 grain) {
    if (registry_.has(kid)) {
        throw EngineError("DUP");
    }
    Kingdom kingdom = make_kingdom(kid, house, gold, grain);
    journal_.capture(kid, nullptr, "FOUND", registry_.turn);
    registry_.add(kingdom);
    registry_.turn += 1;
    return {"OK FOUND id=" + kid + " score=" + to_string(kingdom.score())};
}

vector<string> OperationEngine::develop(const string &kid, const string &asset) {
    Kingdom *kingdom = registry_.get(kid);
    if (kingdom == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    int slot = asset_index(asset);
    i64 level = kingdom->assets[static_cast<size_t>(slot)];
    if (level >= MAX_LEVEL) {
        throw EngineError("LIMIT");
    }
    i64 cost = develop_cost(level);
    if (kingdom->gold < cost) {
        throw EngineError("FUNDS");
    }
    Kingdom before = *kingdom;
    journal_.capture(kid, &before, "DEVELOP", registry_.turn);
    kingdom->gold -= cost;
    kingdom->assets[static_cast<size_t>(slot)] = level + 1;
    registry_.turn += 1;
    return {"OK DEVELOP id=" + kid + " asset=" + ASSETS[static_cast<size_t>(slot)] +
            " level=" + to_string(level + 1) + " gold=" + to_string(kingdom->gold)};
}

vector<string> OperationEngine::recruit(const string &kid, i64 troops) {
    Kingdom *kingdom = registry_.get(kid);
    if (kingdom == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    if (kingdom->troops + troops > MAX_TROOPS) {
        throw EngineError("LIMIT");
    }
    auto cost = recruit_cost(troops);
    if (kingdom->gold < cost.first || kingdom->grain < cost.second) {
        throw EngineError("FUNDS");
    }
    Kingdom before = *kingdom;
    journal_.capture(kid, &before, "RECRUIT", registry_.turn);
    kingdom->gold -= cost.first;
    kingdom->grain -= cost.second;
    kingdom->troops += troops;
    registry_.turn += 1;
    return {"OK RECRUIT id=" + kid + " troops=" + to_string(kingdom->troops) +
            " gold=" + to_string(kingdom->gold) + " grain=" + to_string(kingdom->grain)};
}

vector<string> OperationEngine::march(const string &kid, int index,
                                      const string &territory, i64 sent) {
    Kingdom *kingdom = registry_.get(kid);
    if (kingdom == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    if (sent < MIN_MARCH) {
        throw EngineError("RANGE");
    }
    if (kingdom->troops < sent) {
        throw EngineError("LIMIT");
    }
    Kingdom before = *kingdom;
    journal_.capture(kid, &before, "MARCH", registry_.turn);
    i64 barracks = kingdom->assets[1];
    i64 wall = kingdom->assets[3];
    i64 power = march_power(sent, barracks, wall);
    i64 garrison = garrison_for(index);
    bool victory = power > garrison;
    i64 casualties = victory ? sent / 4 : sent / 2;
    kingdom->troops -= casualties;
    if (victory) {
        kingdom->held.insert(index);
        kingdom->gold += static_cast<i64>(index) * 10;
        kingdom->grain += static_cast<i64>(index) * 5;
    }
    kingdom->status = kingdom->troops > 0 || kingdom->gold > 0 ? "active" : "fallen";
    registry_.turn += 1;
    return {"OK MARCH id=" + kid + " target=" + territory + " result=" +
            (victory ? "VICTORY" : "DEFEAT") + " casualties=" + to_string(casualties) +
            " troops=" + to_string(kingdom->troops) + " territories=" +
            to_string(kingdom->holdings())};
}

}  // namespace engine
