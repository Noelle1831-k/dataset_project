#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

i64 OperationEngine::commit() {
    i64 step = journal_.current_step() + 1;
    journal_.record(step, registry_);
    return step;
}

string OperationEngine::init_realm(const map<string, string> &args) {
    const vector<string> fields = {"realm", "gold", "food", "troops", "terrain"};
    if (!lexer::accepts(args, fields, fields)) {
        return "ERR BAD_ARGS";
    }
    i64 gold = 0;
    i64 food = 0;
    i64 garrison = 0;
    if (!lexer::parse_name(args.at("realm")) ||
        !lexer::parse_int(args.at("gold"), gold) ||
        !lexer::parse_int(args.at("food"), food) ||
        !lexer::parse_int(args.at("troops"), garrison) ||
        !lexer::parse_terrain(args.at("terrain"))) {
        return "ERR BAD_ARGS";
    }
    if (registry_.find_realm(args.at("realm")) != nullptr) {
        return "ERR DUP_REALM";
    }
    if (static_cast<int>(registry_.realms.size()) >= MAX_REALMS) {
        return "ERR LIMIT";
    }
    registry_.realms.push_back(domain::build_realm(
        args.at("realm"), gold, food, garrison, args.at("terrain")));
    return "OK INIT realm=" + args.at("realm") + " step=" + to_string(commit());
}

string OperationEngine::recruit(const map<string, string> &args) {
    const vector<string> fields = {"realm", "army", "troops", "terrain"};
    if (!lexer::accepts(args, fields, fields)) {
        return "ERR BAD_ARGS";
    }
    i64 troops = 0;
    if (!lexer::parse_name(args.at("realm")) ||
        !lexer::parse_name(args.at("army")) ||
        !lexer::parse_int(args.at("troops"), troops) ||
        !lexer::parse_terrain(args.at("terrain")) ||
        troops < 1 || troops > MAX_RECRUIT) {
        return "ERR BAD_ARGS";
    }
    Realm *realm = registry_.find_realm(args.at("realm"));
    if (realm == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (realm->status != "active") {
        return "ERR INACTIVE";
    }
    if (registry_.find_army(args.at("army")) != nullptr) {
        return "ERR DUP_ARMY";
    }
    if (registry_.count_realm_armies(args.at("realm")) >= MAX_ARMIES_PER_REALM) {
        return "ERR LIMIT";
    }
    i64 cost_gold = troops * 2;
    i64 cost_food = troops;
    if (realm->gold < cost_gold || realm->food < cost_food) {
        return "ERR RESOURCE";
    }
    realm->gold -= cost_gold;
    realm->food -= cost_food;
    registry_.armies.push_back(domain::build_army(
        args.at("army"), args.at("realm"), troops, args.at("terrain")));
    return "OK RECRUIT army=" + args.at("army") + " realm=" + args.at("realm") +
           " troops=" + to_string(troops) + " cost_gold=" + to_string(cost_gold) +
           " cost_food=" + to_string(cost_food) + " step=" + to_string(commit());
}

string OperationEngine::march(const map<string, string> &args) {
    const vector<string> fields = {"army", "target"};
    if (!lexer::accepts(args, fields, fields)) {
        return "ERR BAD_ARGS";
    }
    if (!lexer::parse_name(args.at("army")) || !lexer::parse_name(args.at("target"))) {
        return "ERR BAD_ARGS";
    }
    Army *army = registry_.find_army(args.at("army"));
    Realm *target = registry_.find_realm(args.at("target"));
    if (army == nullptr || target == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (army->status == "destroyed") {
        return "ERR DESTROYED";
    }
    Realm *attacker = registry_.find_realm(army->realm);
    if (attacker == nullptr || attacker->status != "active") {
        return "ERR INACTIVE";
    }
    if (args.at("target") == army->realm) {
        return "ERR OWN_TARGET";
    }
    if (target->status != "active") {
        return "ERR CONQUERED";
    }
    Battle battle = domain::resolve_battle(*army, *target);
    army->troops = battle.survivors;
    if (battle.survivors == 0) {
        army->status = "destroyed";
    }
    if (battle.victory) {
        ++attacker->conquered;
        attacker->gold += battle.loot_gold;
        attacker->food += battle.loot_food;
        target->gold -= battle.loot_gold;
        target->food -= battle.loot_food;
        target->garrison = 0;
        target->status = "conquered";
    } else {
        target->garrison -= battle.defender_losses;
    }
    string result = battle.victory ? "VICTORY" : "DEFEAT";
    return "OK MARCH army=" + args.at("army") + " result=" + result +
           " attack=" + to_string(battle.attack) + " defense=" + to_string(battle.defence) +
           " losses=" + to_string(battle.losses) + " survivors=" + to_string(battle.survivors) +
           " target=" + args.at("target") + " step=" + to_string(commit());
}

string OperationEngine::rollback(const map<string, string> &args) {
    const vector<string> fields = {"step"};
    if (!lexer::accepts(args, fields, fields)) {
        return "ERR BAD_ARGS";
    }
    i64 step = 0;
    if (!lexer::parse_int(args.at("step"), step)) {
        return "ERR BAD_ARGS";
    }
    if (step > journal_.current_step()) {
        return "ERR STEP_RANGE";
    }
    Registry restored;
    if (!journal_.restore(step, restored)) {
        return "ERR STEP_RANGE";
    }
    registry_ = restored;
    return "OK ROLLBACK step=" + to_string(step) +
           " realms=" + to_string(registry_.realms.size()) +
           " armies=" + to_string(registry_.armies.size());
}
