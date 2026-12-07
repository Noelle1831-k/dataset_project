#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &repo, JournalLog &journal)
    : repo_(repo), journal_(journal) {}

vector<string> OperationEngine::init(const Args &args) {
    onlyKeys(args, {"gold", "food", "wood", "pop", "land"});
    if (repo_.initialized()) {
        fail(Status::BadArg, "CONFLICT");
    }
    i64 gold = optInt(args, "gold", 600);
    i64 food = optInt(args, "food", 400);
    i64 wood = optInt(args, "wood", 300);
    i64 pop = optInt(args, "pop", 120);
    i64 land = optInt(args, "land", 6);
    for (i64 value : {gold, food, wood}) {
        if (value < 0 || value > RESOURCE_MAX) {
            fail(Status::BadArg, "RANGE");
        }
    }
    if (pop < 0 || pop > 100000 || land < 1 || land > 100) {
        fail(Status::BadArg, "RANGE");
    }
    journal_.record("INIT", repo_.state);
    repo_.start(gold, food, wood, pop, land);
    ostringstream out;
    out << "OK INIT turn=1 gold=" << gold << " food=" << food << " wood=" << wood
        << " pop=" << pop << " land=" << land << " cap=" << repo_.capacity();
    return {out.str()};
}

vector<string> OperationEngine::develop(const Args &args) {
    onlyKeys(args, {"kind", "n"});
    if (!hasKey(args, "kind")) {
        fail(Status::BadArg, "ARG");
    }
    string kind = parseWord(args.at("kind"));
    if (!isDevelopKind(kind)) {
        fail(Status::BadArg, "ARG");
    }
    i64 count = optInt(args, "n", 1);
    if (count < 1 || count > 500) {
        fail(Status::BadArg, "RANGE");
    }
    State &state = repo_.state;
    auto buildIt = BUILDING_COSTS.find(kind);
    if (buildIt != BUILDING_COSTS.end()) {
        const BuildCost &cost = buildIt->second;
        if (state.gold < cost.gold * count || state.wood < cost.wood * count) {
            fail(Status::BadArg, "RESOURCE");
        }
        journal_.record("DEVELOP", state);
        state.gold -= cost.gold * count;
        state.wood -= cost.wood * count;
        if (kind == "farm") {
            state.farm += count;
        } else if (kind == "market") {
            state.market += count;
        } else if (kind == "lumber") {
            state.lumber += count;
        } else {
            state.barracks += count;
        }
    } else {
        const UnitCost &cost = UNIT_COSTS.at(kind);
        if (state.gold < cost.gold * count || state.food < cost.food * count) {
            fail(Status::BadArg, "RESOURCE");
        }
        if (repo_.troops() + count > repo_.capacity()) {
            fail(Status::BadArg, "RANGE");
        }
        journal_.record("DEVELOP", state);
        state.gold -= cost.gold * count;
        state.food -= cost.food * count;
        if (kind == "infantry") {
            state.inf += count;
        } else if (kind == "archer") {
            state.arc += count;
        } else {
            state.cav += count;
        }
    }
    repo_.bump("develops");
    ostringstream out;
    out << "OK DEVELOP kind=" << kind << " n=" << count << " gold=" << state.gold
        << " food=" << state.food << " wood=" << state.wood
        << " troops=" << repo_.troops() << " cap=" << repo_.capacity();
    return {out.str()};
}

vector<string> OperationEngine::march(const Args &args) {
    onlyKeys(args, {"target", "inf", "arc", "cav"});
    i64 target = intArg(args, "target");
    if (target < 1 || target > 8) {
        fail(Status::NotFound, "NOT_FOUND");
    }
    if (repo_.owns(target)) {
        fail(Status::BadArg, "CONFLICT");
    }
    i64 inf = optInt(args, "inf", 0);
    i64 arc = optInt(args, "arc", 0);
    i64 cav = optInt(args, "cav", 0);
    State &state = repo_.state;
    if (inf < 0 || arc < 0 || cav < 0) {
        fail(Status::BadArg, "RANGE");
    }
    if (inf > state.inf || arc > state.arc || cav > state.cav) {
        fail(Status::BadArg, "RANGE");
    }
    i64 sent = inf + arc + cav;
    if (sent == 0) {
        fail(Status::BadArg, "ARG");
    }
    const Province *row = provinceOf(target);
    i64 power = 3 * inf + 5 * arc + 8 * cav;
    i64 defense = row->defense;
    journal_.record("MARCH", state);
    state.marches += 1;
    i64 losses = 0;
    i64 survivors = 0;
    i64 loot = 0;
    string result;
    if (power >= defense) {
        losses = (defense * sent) / (power + defense);
        survivors = sent - losses;
        i64 remaining = losses;
        i64 take = min(inf, remaining);
        remaining -= take;
        state.inf -= take;
        take = min(arc, remaining);
        remaining -= take;
        state.arc -= take;
        take = min(cav, remaining);
        state.cav -= take;
        state.gold += row->loot;
        repo_.annex(target, 2);
        state.wins += 1;
        loot = row->loot;
        result = "win";
    } else {
        losses = sent;
        survivors = 0;
        state.inf -= inf;
        state.arc -= arc;
        state.cav -= cav;
        state.losses += 1;
        result = "loss";
    }
    ostringstream out;
    out << "OK MARCH target=" << target << " result=" << result << " power=" << power
        << " def=" << defense << " losses=" << losses << " survivors=" << survivors
        << " loot=" << loot << " owned=" << state.owned.size();
    return {out.str()};
}

vector<string> OperationEngine::step(const Args &args) {
    onlyKeys(args, {"n"});
    i64 ticks = optInt(args, "n", 1);
    if (ticks < 1 || ticks > 50) {
        fail(Status::BadArg, "RANGE");
    }
    journal_.record("STEP", repo_.state);
    repo_.bump("steps");
    for (i64 i = 0; i < ticks; ++i) {
        tick();
    }
    const State &state = repo_.state;
    ostringstream out;
    out << "OK STEP turn=" << state.turn << " gold=" << state.gold
        << " food=" << state.food << " wood=" << state.wood
        << " pop=" << state.pop << " troops=" << repo_.troops();
    return {out.str()};
}

void OperationEngine::tick() {
    State &state = repo_.state;
    state.gold += state.market * 18;
    state.food += state.farm * 30;
    state.wood += state.lumber * 25;
    state.food -= state.pop / 10 + repo_.troops() / 2;
    state.gold -= repo_.troops() / 4;
    if (state.food < 0) {
        state.food = 0;
        state.pop -= state.pop / 20;
    } else {
        state.pop += state.land * 3 + 1;
        if (state.pop > state.land * 40) {
            state.pop = state.land * 40;
        }
    }
    if (state.gold < 0) {
        state.gold = 0;
    }
    state.turn += 1;
}

vector<string> OperationEngine::undo(const Args &args) {
    onlyKeys(args, {});
    string op;
    State snapshot;
    if (!journal_.rollback(op, snapshot)) {
        fail(Status::Empty, "EMPTY");
    }
    repo_.state = snapshot;
    const State &state = repo_.state;
    ostringstream out;
    out << "OK UNDO op=" << op << " turn=" << state.turn << " gold=" << state.gold
        << " food=" << state.food << " wood=" << state.wood;
    return {out.str()};
}

}  // namespace engine
