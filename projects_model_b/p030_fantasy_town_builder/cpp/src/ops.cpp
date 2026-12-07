#include "common.hpp"

using namespace std;
using namespace engine;

static bool optional_int(const map<string, string>& args, const string& name,
                         i64 fallback, i64 low, i64 high, i64& out) {
    auto found = args.find(name);
    if (found == args.end()) {
        out = fallback;
        return true;
    }
    i64 value = 0;
    if (!lex_int(found->second, value) || value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

static bool affordable(const TownState& state, const Cost& cost) {
    return state.gold >= cost.gold && state.mana >= cost.mana && state.wood >= cost.wood;
}

static string shortage(const Cost& cost) {
    ostringstream text;
    text << "ERR INSUFFICIENT need_gold=" << cost.gold
         << " need_mana=" << cost.mana << " need_wood=" << cost.wood;
    return text.str();
}

string Engine::state_line(const string& prefix) const {
    ostringstream text;
    text << prefix << " tick=" << state.tick << " buildings=" << registry.count()
         << " gold=" << state.gold << " mana=" << state.mana << " wood=" << state.wood
         << " pop=" << state.population << " happy=" << state.happiness;
    return text.str();
}

vector<string> Engine::reset(const map<string, string>& args) {
    i64 gold = 0, mana = 0, wood = 0, pop = 0, happy = 0;
    if (!optional_int(args, "gold", 1200, 0, 1000000, gold) ||
        !optional_int(args, "mana", 900, 0, 1000000, mana) ||
        !optional_int(args, "wood", 800, 0, 1000000, wood) ||
        !optional_int(args, "pop", 20, 0, 100000, pop) ||
        !optional_int(args, "happy", 5000, 0, 10000, happy)) {
        return {"ERR BAD_VALUE"};
    }
    state = {0, gold, mana, wood, pop, happy};
    registry.reset();
    journal.clear();
    ready = true;
    return {state_line("INIT")};
}

vector<string> Engine::build(const map<string, string>& args) {
    auto id_it = args.find("id");
    auto type_it = args.find("type");
    auto x_it = args.find("x");
    auto y_it = args.find("y");
    string id, type;
    i64 x = 0, y = 0, tier = 0;
    if (id_it == args.end() || type_it == args.end() || x_it == args.end() ||
        y_it == args.end() || !lex_id(id_it->second, id) ||
        !lex_type(type_it->second, type) || !lex_int(x_it->second, x) ||
        !lex_int(y_it->second, y) || !optional_int(args, "tier", 1, 1, 3, tier)) {
        return {"ERR BAD_VALUE"};
    }
    if (x < 0 || x >= 20 || y < 0 || y >= 20) {
        return {"ERR OUT_OF_BOUNDS"};
    }
    if (registry.find(id) != nullptr) {
        return {"ERR DUPLICATE id=" + id};
    }
    if (registry.occupied(x, y)) {
        return {"ERR OCCUPIED"};
    }
    const Cost cost = dom_build_cost(type, tier);
    if (!affordable(state, cost)) {
        return {shortage(cost)};
    }
    journal.capture("BUILD", state, registry.all());
    state.gold -= cost.gold;
    state.mana -= cost.mana;
    state.wood -= cost.wood;
    registry.add(dom_make_building(id, type, tier, x, y, state.tick, cost));
    ostringstream text;
    text << "BUILD id=" << id << " type=" << type << " tier=" << tier
         << " x=" << x << " y=" << y << " cost_gold=" << cost.gold
         << " cost_mana=" << cost.mana << " cost_wood=" << cost.wood;
    return {text.str()};
}

vector<string> Engine::upgrade(const map<string, string>& args) {
    auto id_it = args.find("id");
    string id;
    if (id_it == args.end() || !lex_id(id_it->second, id)) {
        return {"ERR BAD_VALUE"};
    }
    Building* item = registry.find(id);
    if (item == nullptr) {
        return {"ERR NOT_FOUND id=" + id};
    }
    if (item->tier >= 3) {
        return {"ERR MAX_TIER id=" + id};
    }
    const Cost cost = dom_upgrade_cost(item->type, item->tier + 1);
    if (!affordable(state, cost)) {
        return {shortage(cost)};
    }
    journal.capture("UPGRADE", state, registry.all());
    state.gold -= cost.gold;
    state.mana -= cost.mana;
    state.wood -= cost.wood;
    item->tier += 1;
    item->invested_gold += cost.gold;
    item->invested_mana += cost.mana;
    item->invested_wood += cost.wood;
    ostringstream text;
    text << "UPGRADE id=" << id << " tier=" << item->tier << " cost_gold=" << cost.gold
         << " cost_mana=" << cost.mana << " cost_wood=" << cost.wood;
    return {text.str()};
}

vector<string> Engine::demolish(const map<string, string>& args) {
    auto id_it = args.find("id");
    string id;
    if (id_it == args.end() || !lex_id(id_it->second, id)) {
        return {"ERR BAD_VALUE"};
    }
    const Building* item = registry.find(id);
    if (item == nullptr) {
        return {"ERR NOT_FOUND id=" + id};
    }
    const i64 gold_refund = item->invested_gold * 25 / 100;
    const i64 mana_refund = item->invested_mana * 25 / 100;
    const i64 wood_refund = item->invested_wood * 25 / 100;
    journal.capture("DEMOLISH", state, registry.all());
    registry.remove(id);
    state.gold += gold_refund;
    state.mana += mana_refund;
    state.wood += wood_refund;
    ostringstream text;
    text << "DEMOLISH id=" << id << " refund_gold=" << gold_refund
         << " refund_mana=" << mana_refund << " refund_wood=" << wood_refund;
    return {text.str()};
}

vector<string> Engine::step(const map<string, string>& args) {
    auto n_it = args.find("n");
    i64 steps = 0;
    if (n_it == args.end() || !lex_int(n_it->second, steps) || steps < 1 || steps > 20) {
        return {"ERR BAD_VALUE"};
    }
    journal.capture("STEP", state, registry.all());
    for (i64 index = 0; index < steps; ++index) {
        tick_once();
    }
    ostringstream text;
    text << "STEP n=" << steps;
    return {state_line(text.str())};
}

vector<string> Engine::undo(const map<string, string>& args) {
    auto n_it = args.find("n");
    i64 steps = 0;
    if (n_it == args.end() || !lex_int(n_it->second, steps) || steps < 1 || steps > 20) {
        return {"ERR BAD_VALUE"};
    }
    optional<Snapshot> snapshot = journal.undo(steps);
    if (!snapshot.has_value()) {
        return {"ERR UNDO_EMPTY"};
    }
    state = snapshot->state;
    registry.reset(snapshot->buildings);
    ostringstream text;
    text << "UNDO n=" << steps;
    return {state_line(text.str())};
}

void Engine::tick_once() {
    i64 gold_prod = 0, mana_prod = 0, wood_prod = 0, joy = 0;
    i64 gold_upkeep = 0, mana_upkeep = 0;
    for (const Building& item : registry.all()) {
        const Rates rates = dom_rates(item);
        const pair<i64, i64> upkeep = dom_upkeep(item);
        gold_prod += rates.gold;
        mana_prod += rates.mana;
        wood_prod += rates.wood;
        joy += rates.joy;
        gold_upkeep += upkeep.first;
        mana_upkeep += upkeep.second;
    }
    state.gold += gold_prod;
    state.mana += mana_prod;
    state.wood += wood_prod;
    i64 shortages = 0;
    if (state.gold < gold_upkeep) {
        state.gold = 0;
        ++shortages;
    } else {
        state.gold -= gold_upkeep;
    }
    if (state.mana < mana_upkeep) {
        state.mana = 0;
        ++shortages;
    } else {
        state.mana -= mana_upkeep;
    }
    const i64 capacity = dom_capacity(registry.all());
    const i64 overcrowded = max<i64>(0, state.population - capacity);
    joy -= shortages * 120 + overcrowded * 40;
    state.happiness = min<i64>(10000, max<i64>(0, state.happiness + joy));
    if (shortages > 0) {
        state.population = max<i64>(0, state.population - 1);
    } else if (state.happiness >= 4000 && state.population < capacity) {
        const i64 growth = 1 + static_cast<i64>(registry.count()) / 4;
        state.population = min(capacity, state.population + growth);
    }
    ++state.tick;
}
