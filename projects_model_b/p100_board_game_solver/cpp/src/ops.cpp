#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() : world_(make_world()) {}

const World& OperationEngine::world() const {
    return world_;
}

World& OperationEngine::world() {
    return world_;
}

const Registry& OperationEngine::registry() const {
    return registry_;
}

Registry& OperationEngine::registry() {
    return registry_;
}

Snapshot OperationEngine::snapshot() const {
    return Snapshot{world_, registry_.snapshot()};
}

void OperationEngine::restore(const Snapshot& snap) {
    world_ = snap.world;
    registry_.restore(snap.units);
}

Result OperationEngine::initialize(const map<string, string>& args) {
    Result result;
    result.err = lex_reject(args, {"rows", "cols", "budget", "limit", "goal_r", "goal_c"});
    if (!result.err.empty()) {
        return result;
    }
    i64 rows = 5, cols = 5, budget = 100, limit = 10, goal_r = 0, goal_c = 0;
    struct Binding { const char* key; i64* slot; };
    vector<Binding> bindings = {
        {"rows", &rows}, {"cols", &cols}, {"budget", &budget},
        {"limit", &limit}, {"goal_r", &goal_r}, {"goal_c", &goal_c},
    };
    for (const Binding& binding : bindings) {
        if (lex_has(args, binding.key)) {
            bool ok = false;
            const i64 value = lex_parse_int(args.at(binding.key), 0, 1000000000, ok);
            if (!ok) {
                result.err = "ARG";
                return result;
            }
            *binding.slot = value;
        }
    }
    if (rows < 1 || cols < 1 || rows > 20 || cols > 20 || limit > 100000 ||
        goal_r >= rows || goal_c >= cols) {
        result.err = "ARG";
        return result;
    }
    world_ = make_world();
    world_.rows = rows;
    world_.cols = cols;
    world_.budget = budget;
    world_.limit = limit;
    world_.goal_r = goal_r;
    world_.goal_c = goal_c;
    world_.energy = budget;
    world_.ready = true;
    registry_.clear();
    journal_.reset(snapshot());
    result.lines.push_back("INIT " + to_string(world_.rows) + " " + to_string(world_.cols) +
                           " " + to_string(world_.goal_r) + " " + to_string(world_.goal_c) +
                           " " + to_string(world_.energy));
    return result;
}

Result OperationEngine::add_unit(const map<string, string>& args) {
    Result result;
    if (!world_.ready) {
        result.err = "INIT";
        return result;
    }
    const vector<string> fields = {"id", "team", "r", "c", "power", "cost"};
    result.err = lex_require(args, fields);
    if (result.err.empty()) {
        result.err = lex_reject(args, fields);
    }
    if (!result.err.empty()) {
        return result;
    }
    string uid;
    string team;
    bool ok_uid = lex_parse_word(args.at("id"), uid);
    bool ok_team = lex_parse_team(args.at("team"), team);
    bool ok_r = false, ok_c = false, ok_power = false, ok_cost = false;
    const i64 r = lex_parse_int(args.at("r"), 0, 19, ok_r);
    const i64 c = lex_parse_int(args.at("c"), 0, 19, ok_c);
    const i64 power = lex_parse_int(args.at("power"), 0, 10000, ok_power);
    const i64 cost = lex_parse_int(args.at("cost"), 0, 1000, ok_cost);
    if (!ok_uid || !ok_team || !ok_r || !ok_c || !ok_power || !ok_cost) {
        result.err = "ARG";
        return result;
    }
    if (!in_bounds(world_, r, c)) {
        result.err = "BOUNDS";
        return result;
    }
    if (registry_.get(uid) != nullptr) {
        result.err = "DUP";
        return result;
    }
    if (registry_.size() >= 64) {
        result.err = "FULL";
        return result;
    }
    if (registry_.occupied(r, c)) {
        result.err = "OCCUPIED";
        return result;
    }
    const Unit unit{uid, team, r, c, power, cost, 0, 0};
    if (dom_validate_unit(unit) != Status::Ok) {
        result.err = "ARG";
        return result;
    }
    registry_.add(unit);
    journal_.record(snapshot());
    result.lines.push_back("ADD " + uid + " " + team + " " + to_string(r) + " " +
                           to_string(c) + " " + to_string(power));
    return result;
}

Result OperationEngine::move_unit(const map<string, string>& args) {
    Result result;
    if (!world_.ready) {
        result.err = "INIT";
        return result;
    }
    const vector<string> fields = {"id", "dr", "dc"};
    result.err = lex_require(args, fields);
    if (result.err.empty()) {
        result.err = lex_reject(args, fields);
    }
    if (!result.err.empty()) {
        return result;
    }
    string uid;
    bool ok_uid = lex_parse_word(args.at("id"), uid);
    bool ok_dr = false, ok_dc = false;
    const i64 dr = lex_parse_int(args.at("dr"), -3, 3, ok_dr);
    const i64 dc = lex_parse_int(args.at("dc"), -3, 3, ok_dc);
    if (!ok_uid || !ok_dr || !ok_dc || (dr == 0 && dc == 0)) {
        result.err = "ARG";
        return result;
    }
    Unit* unit = registry_.get(uid);
    if (unit == nullptr) {
        result.err = "NOTFOUND";
        return result;
    }
    if (world_.tick >= world_.limit) {
        result.err = "LIMIT";
        return result;
    }
    if (world_.energy < unit->cost) {
        result.err = "ENERGY";
        return result;
    }
    const i64 nr = unit->r + dr;
    const i64 nc = unit->c + dc;
    if (!in_bounds(world_, nr, nc)) {
        result.err = "BOUNDS";
        return result;
    }
    if (registry_.occupied(nr, nc, uid)) {
        result.err = "OCCUPIED";
        return result;
    }
    unit->r = nr;
    unit->c = nc;
    unit->moves += 1;
    world_.energy -= unit->cost;
    world_.tick += 1;
    if (world_.claimed_by.empty() && nr == world_.goal_r && nc == world_.goal_c) {
        world_.claimed_by = uid;
        world_.claimed_team = unit->team;
        unit->claimed = 1;
    }
    journal_.record(snapshot());
    result.lines.push_back("MOVE " + uid + " " + to_string(nr) + " " + to_string(nc) +
                           " " + to_string(world_.energy) + " " + to_string(unit->claimed));
    return result;
}

Result OperationEngine::undo(const map<string, string>& args) {
    Result result;
    if (!world_.ready) {
        result.err = "INIT";
        return result;
    }
    result.err = lex_reject(args, {"n"});
    if (!result.err.empty()) {
        return result;
    }
    bool ok = false;
    const i64 steps = lex_parse_int(lex_value(args, "n", "1"), 1, 64, ok);
    if (!ok) {
        result.err = "ARG";
        return result;
    }
    Snapshot restored;
    result.err = journal_.undo(static_cast<size_t>(steps), restored);
    if (!result.err.empty()) {
        return result;
    }
    restore(restored);
    result.lines.push_back("UNDO " + to_string(world_.tick) + " " + to_string(steps));
    return result;
}

i64 OperationEngine::score_of(const Unit& unit) const {
    return unit_score(unit, world_);
}
