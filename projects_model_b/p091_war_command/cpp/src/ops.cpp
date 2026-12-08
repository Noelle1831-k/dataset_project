// Stateful campaign commands, policy gates, and battle execution.
#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(World &world, Registry &registry, JournalLog &journal)
    : world_(world), registry_(registry), journal_(journal) {}

Outcome OperationEngine::fail(const string &code) const {
    return outcome_error(code);
}

void OperationEngine::record() {
    journal_.record(world_, registry_);
}

Outcome OperationEngine::init(const Parsed &parsed) {
    if (!lex_require_keys(parsed, {"supply", "capacity"}).empty()) {
        return fail("SYNTAX");
    }
    i64 supply = 0;
    i64 capacity = 0;
    if (!lex_parse_int(parsed.args.at("supply"), 0, 1000000, supply)) {
        return fail("BAD_ARG");
    }
    if (!lex_parse_int(parsed.args.at("capacity"), 1, 1000, capacity)) {
        return fail("BAD_ARG");
    }
    world_.initialized = true;
    world_.supply = supply;
    world_.capacity = capacity;
    world_.tick = 0;
    registry_.clear();
    journal_.clear();
    return outcome_ok({"OK INIT supply=" + to_string(supply) + " capacity=" +
                       to_string(capacity) + " units=0 tick=0"});
}

Outcome OperationEngine::deploy(const Parsed &parsed) {
    if (!world_.initialized) {
        return fail("NO_INIT");
    }
    if (!lex_require_keys(parsed, {"id", "type", "power", "upkeep", "sector"}).empty()) {
        return fail("SYNTAX");
    }
    const string uid = parsed.args.at("id");
    const string kind = lower_ascii(parsed.args.at("type"));
    const string sector = parsed.args.at("sector");
    if (!lex_valid_id(uid) || !lex_valid_sector(sector)) {
        return fail("BAD_ARG");
    }
    if (!type_valid(kind)) {
        return fail("UNKNOWN_TYPE");
    }
    i64 power = 0;
    i64 upkeep = 0;
    if (!lex_parse_int(parsed.args.at("power"), 1, 9999, power)) {
        return fail("BAD_ARG");
    }
    if (!lex_parse_int(parsed.args.at("upkeep"), 0, 9999, upkeep)) {
        return fail("BAD_ARG");
    }
    if (registry_.find(uid) != nullptr) {
        return fail("DUPLICATE");
    }
    if (registry_.count() + 1 > world_.capacity) {
        return fail("CAPACITY");
    }
    if (registry_.total_upkeep() + upkeep > world_.supply) {
        return fail("SUPPLY");
    }
    record();
    registry_.add(dom_build_unit(uid, kind, power, upkeep, sector));
    world_.tick += 1;
    i64 left = world_.supply - registry_.total_upkeep();
    return outcome_ok({"OK DEPLOY id=" + uid + " type=" + kind + " power=" +
                       to_string(power) + " upkeep=" + to_string(upkeep) +
                       " sector=" + sector + " supply_left=" + to_string(left) +
                       " tick=" + to_string(world_.tick)});
}

Outcome OperationEngine::order(const Parsed &parsed) {
    if (!world_.initialized) {
        return fail("NO_INIT");
    }
    if (!lex_require_keys(parsed, {"id", "action"}, {"sector", "target"}).empty()) {
        return fail("SYNTAX");
    }
    const string uid = parsed.args.at("id");
    const string action = lower_ascii(parsed.args.at("action"));
    const vector<string> actions = {"march", "fortify", "rally", "disband", "assault"};
    if (!lex_valid_id(uid) ||
        find(actions.begin(), actions.end(), action) == actions.end()) {
        return fail("BAD_ARG");
    }
    Unit *unit = registry_.find(uid);
    if (unit == nullptr) {
        return fail("NOT_FOUND");
    }
    if (action == "march") {
        if (parsed.args.count("sector") == 0 || parsed.args.count("target") != 0) {
            return fail("SYNTAX");
        }
        const string sector = parsed.args.at("sector");
        if (!lex_valid_sector(sector)) {
            return fail("BAD_ARG");
        }
        record();
        unit->sector = sector;
        unit->status = Posture::Marching;
        world_.tick += 1;
        return outcome_ok({"OK ORDER id=" + uid + " action=march sector=" + sector +
                           " status=" + MARCHING + " tick=" + to_string(world_.tick)});
    }
    if (action == "fortify") {
        if (parsed.args.count("sector") != 0 || parsed.args.count("target") != 0) {
            return fail("SYNTAX");
        }
        record();
        unit->status = Posture::Fortified;
        world_.tick += 1;
        return outcome_ok({"OK ORDER id=" + uid + " action=fortify status=" + FORTIFIED +
                           " tick=" + to_string(world_.tick)});
    }
    if (action == "rally") {
        if (parsed.args.count("sector") != 0 || parsed.args.count("target") != 0) {
            return fail("SYNTAX");
        }
        if (registry_.total_upkeep() + 2 > world_.supply) {
            return fail("SUPPLY");
        }
        record();
        unit->power += 10;
        unit->upkeep += 2;
        unit->status = Posture::Garrison;
        world_.tick += 1;
        i64 left = world_.supply - registry_.total_upkeep();
        return outcome_ok({"OK ORDER id=" + uid + " action=rally power=" +
                           to_string(unit->power) + " upkeep=" + to_string(unit->upkeep) +
                           " supply_left=" + to_string(left) + " tick=" +
                           to_string(world_.tick)});
    }
    if (action == "disband") {
        if (parsed.args.count("sector") != 0 || parsed.args.count("target") != 0) {
            return fail("SYNTAX");
        }
        record();
        registry_.remove(uid);
        world_.tick += 1;
        return outcome_ok({"OK ORDER id=" + uid + " action=disband removed=1 units=" +
                           to_string(registry_.count()) + " tick=" +
                           to_string(world_.tick)});
    }
    if (parsed.args.count("target") == 0 || parsed.args.count("sector") != 0) {
        return fail("SYNTAX");
    }
    const string target_id = parsed.args.at("target");
    if (!lex_valid_id(target_id) || target_id == uid) {
        return fail("BAD_ARG");
    }
    Unit *target = registry_.find(target_id);
    if (target == nullptr) {
        return fail("NOT_FOUND");
    }
    record();
    i64 attacker_score = dom_battle_score(*unit, true);
    i64 defender_score = dom_battle_score(*target, false);
    Unit *winner = nullptr;
    Unit *loser = nullptr;
    if (attacker_score >= defender_score) {
        winner = unit;
        loser = target;
    } else {
        winner = target;
        loser = unit;
    }
    Unit loser_copy = *loser;
    string captured_sector = target->sector;
    registry_.remove(loser->uid);
    dom_after_battle(*winner, loser_copy);
    if (winner == unit) {
        winner->sector = captured_sector;
    }
    world_.tick += 1;
    return outcome_ok({"OK ORDER id=" + uid + " action=assault winner=" + winner->uid +
                       " loser=" + loser_copy.uid + " power=" + to_string(winner->power) +
                       " sector=" + winner->sector + " tick=" + to_string(world_.tick)});
}
}  // namespace engine
