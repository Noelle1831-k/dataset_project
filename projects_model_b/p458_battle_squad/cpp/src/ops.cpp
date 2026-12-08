#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() : journal(registry.units, battle) {}

string engine::ops_result_label(bool won) {
    return won ? "WIN" : "LOSS";
}

vector<string> engine::ops_run(OperationEngine& engine, const string& command,
                               const Fields& fields) {
    if (command == "RECRUIT") {
        return engine.recruit(fields);
    }
    if (command == "UPDATE") {
        return engine.update(fields);
    }
    if (command == "REMOVE") {
        return engine.remove(fields);
    }
    if (command == "DRILL") {
        return engine.drill(fields);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(fields);
    }
    lex_fail(Status::Unknown);
}

vector<string> engine::OperationEngine::recruit(const Fields& fields) {
    lex_require_keys(fields, {"id", "name", "role", "power", "stamina", "cost"});
    string id = lex_id(fields);
    string name = lex_text(fields, "name", 24);
    Role role = lex_role(fields);
    i64 power = lex_int(fields, "power", 0, 999);
    i64 stamina = lex_int(fields, "stamina", 0, 999);
    i64 cost = lex_int(fields, "cost", 1, 99);
    if (registry.find(id) != nullptr) {
        lex_fail(Status::Duplicate);
    }
    if (!registry.add(dom_build(id, name, role, power, stamina, cost))) {
        lex_fail(Status::Full);
    }
    journal.commit(registry.units, battle);
    ++tick;
    return {"OK RECRUIT " + id + " units=" + to_string(reg_size(registry))};
}

vector<string> engine::OperationEngine::update(const Fields& fields) {
    lex_require_keys(fields, {"id", "power", "stamina", "cost"});
    string id = lex_id(fields);
    optional<i64> power = lex_optional_int(fields, "power", 0, 999);
    optional<i64> stamina = lex_optional_int(fields, "stamina", 0, 999);
    optional<i64> cost = lex_optional_int(fields, "cost", 1, 99);
    if (!power.has_value() && !stamina.has_value() && !cost.has_value()) {
        lex_fail(Status::Missing);
    }
    Unit* changed = registry.update(id, power, stamina, cost);
    if (changed == nullptr) {
        lex_fail(Status::NotFound);
    }
    string line = "OK UPDATE " + id + " power=" + to_string(changed->power) +
                  " stamina=" + to_string(changed->stamina) +
                  " cost=" + to_string(changed->cost);
    journal.commit(registry.units, battle);
    ++tick;
    return {line};
}

vector<string> engine::OperationEngine::remove(const Fields& fields) {
    lex_require_keys(fields, {"id"});
    string id = lex_id(fields);
    Unit removed;
    if (!registry.remove(id, removed)) {
        lex_fail(Status::NotFound);
    }
    journal.commit(registry.units, battle);
    ++tick;
    return {"OK REMOVE " + id + " units=" + to_string(registry.count())};
}

vector<string> engine::OperationEngine::drill(const Fields& fields) {
    lex_require_keys(fields, {"wave"});
    optional<i64> wave_value = lex_optional_int(fields, "wave", 1, 20);
    i64 wave = wave_value.value_or(1);
    vector<const Unit*> active;
    for (const Unit& unit : registry.units) {
        if (unit.active == 1) {
            active.push_back(&unit);
        }
    }
    if (active.empty()) {
        lex_fail(Status::Empty);
    }
    i64 attack = 0;
    i64 defense = 0;
    for (const Unit* unit : active) {
        attack += dom_adjusted_power(*unit);
        defense += unit->stamina;
    }
    attack += 7 * static_cast<i64>(active.size()) + wave * 3;
    defense += 5 * static_cast<i64>(active.size());
    i64 enemy_attack = 50 + wave * 17;
    i64 enemy_defense = 70 + wave * 12;
    i64 team_edge = attack + defense / 2;
    i64 enemy_edge = enemy_attack + enemy_defense / 2;
    i64 margin = team_edge - enemy_edge;
    bool won = team_edge >= enemy_edge;
    i64 score = 0;
    if (won) {
        score = 500 + margin * 3 + static_cast<i64>(active.size()) * 10;
        ++battle.wins;
    } else {
        score = max<i64>(0, 200 + margin * 2);
        ++battle.losses;
    }
    battle.total_score += score;
    if (score > battle.best_score) {
        battle.best_score = score;
    }
    battle.last_wave = wave;
    journal.commit(registry.units, battle);
    ++tick;
    string result = ops_result_label(won);
    return {"OK DRILL result=" + result + " wave=" + to_string(wave) +
            " score=" + to_string(score) + " attack=" + to_string(attack) +
            " defense=" + to_string(defense) + " enemy=" + to_string(enemy_edge) +
            " wins=" + to_string(battle.wins) + " losses=" + to_string(battle.losses)};
}

vector<string> engine::OperationEngine::rollback(const Fields& fields) {
    lex_require_keys(fields, {"steps"});
    optional<i64> step_value = lex_optional_int(fields, "steps", 1, 16);
    i64 steps = step_value.value_or(1);
    if (steps > jrn_reachable(journal)) {
        lex_fail(Status::History);
    }
    vector<Unit> restored_units;
    Battle restored_battle;
    if (!journal.rollback(static_cast<int>(steps), restored_units, restored_battle)) {
        lex_fail(Status::History);
    }
    registry.units = restored_units;
    battle = restored_battle;
    ++tick;
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " units=" + to_string(registry.count()) +
            " wins=" + to_string(battle.wins) +
            " losses=" + to_string(battle.losses)};
}
