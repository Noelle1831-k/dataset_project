#include "common.hpp"
using namespace std;
using namespace engine;

Result engine::opsRegister(Registry& registry, Journal& journal, i64& turns,
                           const Command& command) {
    Status status = lexCheckKeys(command, {"id", "name", "gold", "food", "troops", "pop"});
    if (status != Status::Ok) return errResult(status);
    const string& kid = command.params.at("id");
    const string& name = command.params.at("name");
    if (!lexValidAtom(kid, 16) || !lexValidAtom(name, 20)) return errResult(Status::BadArg);
    i64 gold, food, troops, pop;
    for (auto item : {make_pair(&gold, "gold"), make_pair(&food, "food"),
                      make_pair(&troops, "troops"), make_pair(&pop, "pop")}) {
        status = lexParseUint(command.params.at(item.second), *item.first);
        if (status != Status::Ok) return errResult(status);
    }
    if (gold > MAX_RESOURCE || food > MAX_RESOURCE || troops > MAX_RESOURCE ||
        pop < 1 || pop > MAX_POP) return errResult(Status::BadArg);
    if (regGet(registry, kid) != nullptr) return errResult(Status::Duplicate);
    if (static_cast<int>(registry.items.size()) >= registry.capacity) return errResult(Status::Limit);
    jrnCapture(journal, registry, turns);
    regAdd(registry, domMakeKingdom(kid, name, gold, food, troops, pop));
    return okResult({"OK REGISTER id=" + kid});
}

Result engine::opsBuild(Registry& registry, Journal& journal, i64& turns,
                        const Command& command) {
    Status status = lexCheckKeys(command, {"id", "type"});
    if (status != Status::Ok) return errResult(status);
    Kingdom* kingdom = regGet(registry, command.params.at("id"));
    if (kingdom == nullptr) return errResult(Status::NotFound);
    const string& kind = command.params.at("type");
    if (find(BUILD_TYPES.begin(), BUILD_TYPES.end(), kind) == BUILD_TYPES.end()) {
        return errResult(Status::BadArg);
    }
    auto cost = BUILD_COST.at(kind);
    if (kingdom->gold < cost.first || kingdom->food < cost.second) {
        return errResult(Status::Insufficient);
    }
    jrnCapture(journal, registry, turns);
    kingdom->gold -= cost.first;
    kingdom->food -= cost.second;
    if (kind == "farm") ++kingdom->farm;
    else if (kind == "barracks") ++kingdom->barracks;
    else if (kind == "market") ++kingdom->market;
    else ++kingdom->wall;
    kingdom->stability = domClamp(kingdom->stability + 2, 0, 100);
    return okResult({"OK BUILD id=" + command.params.at("id") + " type=" + kind});
}

Result engine::opsAct(Registry& registry, Journal& journal, i64& turns,
                      const Command& command) {
    Status status = lexCheckKeys(command, {"id", "action", "amount"});
    if (status != Status::Ok) return errResult(status);
    Kingdom* kingdom = regGet(registry, command.params.at("id"));
    if (kingdom == nullptr) return errResult(Status::NotFound);
    const string& action = command.params.at("action");
    if (action != "harvest" && action != "train" && action != "trade" && action != "patrol") {
        return errResult(Status::BadArg);
    }
    i64 amount = 0;
    status = lexParseUint(command.params.at("amount"), amount);
    if (status != Status::Ok) return errResult(status);
    if (amount < 1 || amount > 500) return errResult(Status::BadArg);
    if (action == "train" && (kingdom->gold < amount * 2 || kingdom->food < amount)) {
        return errResult(Status::Insufficient);
    }
    if (action == "trade" && kingdom->food < amount * 2) return errResult(Status::Insufficient);
    if (action == "patrol" && kingdom->food < amount) return errResult(Status::Insufficient);
    jrnCapture(journal, registry, turns);
    if (action == "harvest") {
        kingdom->food = domClamp(kingdom->food + amount * (1 + kingdom->farm / 2), 0, MAX_RESOURCE);
    } else if (action == "train") {
        kingdom->gold -= amount * 2;
        kingdom->food -= amount;
        kingdom->troops = domClamp(kingdom->troops + amount, 0, MAX_RESOURCE);
    } else if (action == "trade") {
        kingdom->food -= amount * 2;
        kingdom->gold = domClamp(kingdom->gold + amount + kingdom->market * 2, 0, MAX_RESOURCE);
    } else {
        kingdom->food -= amount;
        kingdom->stability = domClamp(kingdom->stability + amount / 10 + 1, 0, 100);
    }
    return okResult({"OK ACT id=" + command.params.at("id") + " action=" + action +
                     " amount=" + to_string(amount)});
}

Result engine::opsStep(Registry& registry, Journal& journal, i64& turns,
                       const Command& command) {
    Status status = lexCheckKeys(command, {"ticks"});
    if (status != Status::Ok) return errResult(status);
    i64 ticks = 0;
    status = lexParseUint(command.params.at("ticks"), ticks);
    if (status != Status::Ok) return errResult(status);
    if (ticks < 1 || ticks > 50) return errResult(Status::BadArg);
    jrnCapture(journal, registry, turns);
    for (i64 tick = 0; tick < ticks; ++tick) {
        for (Kingdom& k : registry.items) {
            k.gold = domClamp(k.gold + k.market * 4 + k.pop / 25, 0, MAX_RESOURCE);
            k.food = domClamp(k.food + k.farm * 3 + k.pop / 40, 0, MAX_RESOURCE);
            i64 upkeep = k.troops / 5 + k.pop / 50;
            if (k.food >= upkeep) k.food -= upkeep;
            else {
                k.food = 0;
                k.stability = domClamp(k.stability - 2, 0, 100);
            }
            k.pop = domClamp(k.pop + k.pop / 50 + k.farm / 2, 1, MAX_POP);
            auto counts = regRelationCounts(registry, k.kid);
            if (counts.second > 0) k.stability = domClamp(k.stability - counts.second, 0, 100);
            else k.stability = domClamp(k.stability + 1, 0, 100);
        }
    }
    turns += ticks;
    return okResult({"OK STEP ticks=" + to_string(ticks)});
}

Result engine::opsDiplomacy(Registry& registry, Journal& journal, i64& turns,
                            const Command& command) {
    Status status = lexCheckKeys(command, {"a", "b", "stance"});
    if (status != Status::Ok) return errResult(status);
    const string& left = command.params.at("a");
    const string& right = command.params.at("b");
    const string& stance = command.params.at("stance");
    if (left == right) return errResult(Status::BadArg);
    if (regGet(registry, left) == nullptr || regGet(registry, right) == nullptr) {
        return errResult(Status::NotFound);
    }
    if (find(STANCES.begin(), STANCES.end(), stance) == STANCES.end()) {
        return errResult(Status::BadArg);
    }
    jrnCapture(journal, registry, turns);
    regRelationSet(registry, left, right, stance);
    if (stance == "war" || stance == "ally") {
        i64 delta = stance == "war" ? -5 : 3;
        for (const string& kid : {left, right}) {
            Kingdom* kingdom = regGet(registry, kid);
            kingdom->stability = domClamp(kingdom->stability + delta, 0, 100);
        }
    }
    return okResult({"OK DIPLOMACY a=" + left + " b=" + right + " stance=" + stance});
}

Result engine::opsRollback(Registry& registry, Journal& journal, i64& turns,
                           const Command& command) {
    Status status = lexCheckKeys(command, {"steps"});
    if (status != Status::Ok) return errResult(status);
    i64 steps = 0;
    status = lexParseUint(command.params.at("steps"), steps);
    if (status != Status::Ok) return errResult(status);
    if (steps < 1 || steps > 32) return errResult(Status::BadArg);
    status = jrnRollback(journal, registry, steps, turns);
    if (status != Status::Ok) return errResult(status);
    return okResult({"OK ROLLBACK steps=" + to_string(steps)});
}
