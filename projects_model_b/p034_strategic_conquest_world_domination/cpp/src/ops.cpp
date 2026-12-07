#include "common.hpp"

using namespace std;
using namespace engine;

void Engine::record(const string& label) {
    journal.push(label, state);
}

Result Engine::init(const Args& args) {
    if (state.initialized) return failure("ALREADY_INIT");
    if (!hasKey(args, "name")) return failure("MISSING_ARG");
    const string& raw = args.at("name");
    if (raw.size() < 1 || raw.size() > 16) return failure("BAD_ARG");
    for (char ch : raw) {
        if (!(isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return failure("BAD_ARG");
        }
    }
    string name = upperOf(raw);
    record("INIT");
    state.registry = Registry();
    for (const Territory& territory : buildWorld()) {
        if (!territory.valid()) return failure("CORRUPT");
        state.registry.add(territory);
    }
    state.faction = name;
    state.gold = 40;
    state.turn = 0;
    state.initialized = true;
    return success({"OK INIT faction=" + name + " territories="
                    + to_string(state.registry.count()) + " gold="
                    + to_string(state.gold)});
}

Result Engine::recruit(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    i64 troops = 0;
    string code;
    if (!intArg(args, "troops", 1, 60, &troops, &code)) return failure(code);
    Territory* capital = state.registry.get(capitalId());
    if (capital == nullptr || capital->owner != "PLAYER") {
        return failure("NOT_OWNED");
    }
    if (capital->troops + troops > capacity(*capital)) {
        return failure("CAPACITY");
    }
    i64 cost = troops * 2;
    if (state.gold < cost) return failure("NO_GOLD");
    record("RECRUIT");
    state.gold -= cost;
    capital->troops += troops;
    return success({"OK RECRUIT troops=" + to_string(troops) + " gold="
                    + to_string(state.gold) + " capital_troops="
                    + to_string(capital->troops)});
}

Result Engine::fortify(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    string code;
    string tid = idArg(args, "territory", &code);
    if (!code.empty()) return failure(code);
    i64 points = 0;
    if (!intArg(args, "points", 1, 10, &points, &code)) return failure(code);
    Territory* target = state.registry.get(tid);
    if (target == nullptr) return failure("NOT_FOUND");
    if (target->owner != "PLAYER") return failure("NOT_OWNED");
    if (target->fort + points > 10) return failure("MAX_FORT");
    i64 cost = points * 3;
    if (state.gold < cost) return failure("NO_GOLD");
    record("FORTIFY");
    state.gold -= cost;
    target->fort += points;
    return success({"OK FORTIFY territory=" + tid + " fort="
                    + to_string(target->fort) + " gold=" + to_string(state.gold)});
}

Result Engine::march(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    string code;
    string srcId = idArg(args, "from", &code);
    if (!code.empty()) return failure(code);
    string dstId = idArg(args, "to", &code);
    if (!code.empty()) return failure(code);
    i64 troops = 0;
    if (!intArg(args, "troops", 1, 400, &troops, &code)) return failure(code);
    if (srcId == dstId) return failure("SAME_TERR");
    Territory* src = state.registry.get(srcId);
    Territory* dst = state.registry.get(dstId);
    if (src == nullptr || dst == nullptr) return failure("NOT_FOUND");
    if (src->owner != "PLAYER") return failure("NOT_OWNED");
    if (src->troops < troops) return failure("NO_TROOPS");
    record("MARCH");
    src->troops -= troops;
    if (dst->owner == "PLAYER") {
        dst->troops += troops;
        return success({"OK MARCH result=MOVE from=" + srcId + " to=" + dstId
                        + " committed=" + to_string(troops) + " source_troops="
                        + to_string(src->troops) + " target_troops="
                        + to_string(dst->troops)});
    }
    i64 defense = (dst->troops * terrainDef(dst->terrain)) / 100 + dst->fort * 25;
    i64 attack = troops * 100;
    if (attack >= defense) {
        i64 losses = defense / 100;
        if (losses >= troops) losses = troops - 1;
        i64 survivors = troops - losses;
        dst->owner = "PLAYER";
        dst->troops = survivors;
        dst->fort = 0;
        return success({"OK MARCH result=WIN from=" + srcId + " to=" + dstId
                        + " committed=" + to_string(troops) + " losses="
                        + to_string(losses) + " survivors=" + to_string(survivors)
                        + " owner=PLAYER fort=0"});
    }
    i64 survivors = troops / 2;
    i64 losses = troops - survivors;
    src->troops += survivors;
    dst->troops = max<i64>(0, dst->troops - attack / 300);
    return success({"OK MARCH result=LOSS from=" + srcId + " to=" + dstId
                    + " committed=" + to_string(troops) + " losses="
                    + to_string(losses) + " survivors=" + to_string(survivors)
                    + " defender_troops=" + to_string(dst->troops)});
}

Result Engine::tick(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    i64 turns = 0;
    string code;
    if (!intArg(args, "turns", 1, 20, &turns, &code)) return failure(code);
    record("TICK");
    i64 income = 0;
    vector<string> ids = state.registry.ids();
    for (i64 step = 0; step < turns; ++step) {
        for (const string& tid : ids) {
            Territory* territory = state.registry.get(tid);
            if (territory == nullptr || territory->owner != "PLAYER") continue;
            i64 gain = territory->resource * 2;
            income += gain;
            state.gold += gain;
            territory->troops = min(capacity(*territory), territory->troops + 1);
        }
        state.turn += 1;
    }
    return success({"OK TICK turns=" + to_string(turns) + " income="
                    + to_string(income) + " gold=" + to_string(state.gold)
                    + " turn=" + to_string(state.turn) + " troops="
                    + to_string(state.registry.totalTroops())});
}

Result Engine::rollback(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    i64 steps = 0;
    string code;
    if (!intArg(args, "steps", 1, 64, &steps, &code)) return failure(code);
    GameState snap;
    if (!journal.rollback(steps, &snap)) return failure("NO_HISTORY");
    state = snap;
    return success({"OK ROLLBACK steps=" + to_string(steps) + " turn="
                    + to_string(state.turn) + " gold=" + to_string(state.gold)
                    + " journal=" + to_string(journal.size())});
}

Result Engine::inspect(const Args& args) {
    if (!state.initialized) return failure("NOT_INIT");
    string code;
    string tid = idArg(args, "territory", &code);
    if (!code.empty()) return failure(code);
    const Territory* target = state.registry.get(tid);
    if (target == nullptr) return failure("NOT_FOUND");
    return success({renderTerritory(*target)});
}
