#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &reg, Journal &jrn) : registry(reg), journal(jrn) {}

void OperationEngine::mark(const string &action) {
    journal.record(registry.snapshot(), action);
}

string OperationEngine::init(const Tokens &tokens) {
    i64 gold = lex_uint(tokens, "gold", 0, MAX_RESOURCE);
    i64 food = lex_uint(tokens, "food", 0, MAX_RESOURCE);
    i64 army = lex_uint(tokens, "army", 0, MAX_ARMY);
    registry.reset(gold, food, army);
    journal.clear();
    ostringstream out;
    out << "OK INIT turn=0 gold=" << gold << " food=" << food << " army=" << army;
    return out.str();
}

string OperationEngine::build(const Tokens &tokens) {
    if (!registry.active) return "ERR STATE";
    auto id_it = tokens.find("id");
    auto type_it = tokens.find("type");
    string build_id = id_it == tokens.end() ? "" : id_it->second;
    string kind = type_it == tokens.end() ? "" : type_it->second;
    if (!dom_valid_id(build_id) || !dom_valid_type(kind)) return "ERR ARG";
    Building *existing = registry.lookup(build_id);
    if (existing != nullptr && existing->type != kind) return "ERR CONFLICT";
    if (existing != nullptr && existing->level >= MAX_LEVEL) return "ERR LIMIT";
    if (existing == nullptr && registry.count() >= MAX_BUILDINGS) return "ERR LIMIT";
    const BuildSpec &spec = dom_spec(kind);
    i64 factor = existing == nullptr ? 1 : static_cast<i64>(existing->level);
    i64 gold_cost = spec.gold * factor;
    i64 food_cost = spec.food * factor;
    if (registry.gold < gold_cost || registry.food < food_cost) return "ERR RESOURCE";
    mark("BUILD");
    registry.gold -= gold_cost;
    registry.food -= food_cost;
    Building *building = existing;
    if (building == nullptr) building = &registry.add(build_id, kind);
    else building->level++;
    ostringstream out;
    out << "OK BUILD id=" << build_id << " type=" << kind << " level=" << building->level
        << " turn=" << registry.turn << " gold=" << registry.gold << " food=" << registry.food;
    return out.str();
}

string OperationEngine::recruit(const Tokens &tokens) {
    if (!registry.active) return "ERR STATE";
    i64 count = lex_uint(tokens, "n", 1, 2000);
    i64 bonus = static_cast<i64>(registry.barracks_count()) * count / 10;
    i64 added = count + bonus;
    i64 gold_cost = count * 2;
    if (registry.gold < gold_cost || registry.food < count) return "ERR RESOURCE";
    if (registry.army + added > MAX_ARMY) return "ERR LIMIT";
    mark("RECRUIT");
    registry.gold -= gold_cost;
    registry.food -= count;
    registry.army += added;
    ostringstream out;
    out << "OK RECRUIT requested=" << count << " added=" << added << " army=" << registry.army
        << " gold=" << registry.gold << " food=" << registry.food;
    return out.str();
}

string OperationEngine::raid(const Tokens &tokens) {
    if (!registry.active) return "ERR STATE";
    auto target_it = tokens.find("target");
    string target = target_it == tokens.end() ? "" : target_it->second;
    if (!dom_valid_id(target) || target.size() > 12) return "ERR ARG";
    i64 unit_limit = min<i64>(100000, registry.army);
    i64 units = lex_uint(tokens, "units", 1, unit_limit);
    i64 defense = dom_raid_defense(target);
    i64 power = units * 3 + static_cast<i64>(registry.barracks_count()) * 15;
    mark("RAID");
    registry.raids++;
    ostringstream out;
    if (power > defense) {
        i64 casualties = min<i64>(units, defense / 5);
        i64 loot_gold = 50 + defense;
        i64 loot_food = 30 + defense / 2;
        registry.army -= casualties;
        registry.gold = min<i64>(MAX_RESOURCE, registry.gold + loot_gold);
        registry.food = min<i64>(MAX_RESOURCE, registry.food + loot_food);
        registry.wins++;
        out << "OK RAID target=" << target << " result=WIN power=" << power
            << " defense=" << defense << " casualties=" << casualties
            << " loot_gold=" << loot_gold << " loot_food=" << loot_food
            << " gold=" << registry.gold << " food=" << registry.food << " army=" << registry.army;
        return out.str();
    }
    i64 casualties = units / 2 + units % 2;
    registry.army -= casualties;
    registry.losses++;
    out << "OK RAID target=" << target << " result=LOSS power=" << power
        << " defense=" << defense << " casualties=" << casualties
        << " loot_gold=0 loot_food=0 gold=" << registry.gold << " food=" << registry.food
        << " army=" << registry.army;
    return out.str();
}

string OperationEngine::step(const Tokens &tokens) {
    if (!registry.active) return "ERR STATE";
    i64 turns = lex_uint(tokens, "turns", 1, MAX_TURNS);
    mark("STEP");
    i64 food_yield = 0;
    i64 gold_yield = 0;
    for (const auto &entry : registry.buildings) {
        const BuildSpec &spec = dom_spec(entry.second.type);
        food_yield += spec.food_yield * static_cast<i64>(entry.second.level);
        gold_yield += spec.gold_yield * static_cast<i64>(entry.second.level);
    }
    i64 total_food = 0;
    i64 total_gold = 0;
    i64 total_upkeep = 0;
    int alerts = 0;
    for (i64 tick = 0; tick < turns; tick++) {
        registry.turn++;
        registry.food = min<i64>(MAX_RESOURCE, registry.food + food_yield);
        registry.gold = min<i64>(MAX_RESOURCE, registry.gold + gold_yield);
        total_food += food_yield;
        total_gold += gold_yield;
        i64 upkeep = registry.army / 20;
        total_upkeep += upkeep;
        if (registry.food >= upkeep) {
            registry.food -= upkeep;
        } else {
            registry.food = 0;
            i64 loss = registry.army > 0 ? max<i64>(1, registry.army / 10) : 0;
            registry.army = max<i64>(0, registry.army - loss);
            registry.alerts++;
            alerts++;
        }
    }
    ostringstream out;
    out << "OK STEP turns=" << turns << " turn=" << registry.turn << " gold=" << registry.gold
        << " food=" << registry.food << " army=" << registry.army << " gold_gain=" << total_gold
        << " food_gain=" << total_food << " upkeep=" << total_upkeep << " alerts=" << alerts;
    return out.str();
}

string OperationEngine::rollback(const Tokens &tokens) {
    if (!registry.active) return "ERR STATE";
    i64 steps = lex_uint(tokens, "n", 1, 32);
    Snapshot snap;
    if (!journal.take(static_cast<int>(steps), snap)) return "ERR EMPTY";
    registry.load(snap);
    ostringstream out;
    out << "OK ROLLBACK n=" << steps << " turn=" << registry.turn
        << " gold=" << registry.gold << " food=" << registry.food << " army=" << registry.army;
    return out.str();
}
