#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> fail(const string &code) { return {"ERR " + code}; }
vector<string> ok(const string &line) { return {line}; }
}

vector<string> OperationEngine::execute(const string &command, const vector<string> &tokens) {
    if (command == "INIT") return apply_init(tokens);
    if (command == "REGISTER") return apply_register(tokens);
    if (command == "MOVE") return apply_move(tokens);
    if (command == "FIRE") return apply_fire(tokens);
    if (command == "FILTER") return apply_filter(tokens);
    if (command == "UNDO") return apply_undo(tokens);
    if (command == "REPORT") return apply_report(tokens);
    return fail("UNKNOWN_CMD");
}

vector<string> OperationEngine::apply_init(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"size"}, {"size"});
    if (!args.error.empty()) return fail(args.error);
    i64 size = 0;
    if (!parse_int(args.values["size"], 2, 200, size)) return fail("BAD_ARG");
    repo_.reset(size);
    journal_.clear();
    return ok("OK INIT size=" + to_string(size));
}

vector<string> OperationEngine::apply_register(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"id", "kind", "x", "y"}, {"id", "kind", "x", "y"});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    auto ident = parse_ident(args.values["id"]);
    auto kind = parse_kind(args.values["kind"]);
    i64 x = 0, y = 0;
    bool xok = parse_int(args.values["x"], 0, repo_.size() - 1, x);
    bool yok = parse_int(args.values["y"], 0, repo_.size() - 1, y);
    if (!ident || !kind || !xok || !yok) return fail("BAD_ARG");
    if (repo_.get(*ident) != nullptr) return fail("DUPLICATE");
    Tank tank = build_tank(*ident, *kind, x, y);
    RegistryState frame = repo_.snapshot();
    repo_.add(tank);
    journal_.record(frame);
    return ok("OK REGISTER id=" + *ident + " kind=" + *kind + " hp=" + to_string(tank.hp));
}

vector<string> OperationEngine::apply_move(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"id", "dx", "dy"}, {"id", "dx", "dy"});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    auto ident = parse_ident(args.values["id"]);
    i64 dx = 0, dy = 0;
    if (!ident || !parse_int(args.values["dx"], -10, 10, dx) ||
        !parse_int(args.values["dy"], -10, 10, dy)) return fail("BAD_ARG");
    Tank *tank = repo_.get(*ident);
    if (tank == nullptr) return fail("NOT_FOUND");
    if (!tank->alive) return fail("DEAD");
    i64 steps = llabs(dx) + llabs(dy);
    if (steps == 0 || steps > tank->speed) return fail("BAD_MOVE");
    RegistryState frame = repo_.snapshot();
    tank->x = max<i64>(0, min<i64>(tank->x + dx, repo_.size() - 1));
    tank->y = max<i64>(0, min<i64>(tank->y + dy, repo_.size() - 1));
    repo_.advance();
    journal_.record(frame);
    return ok("OK MOVE id=" + *ident + " x=" + to_string(tank->x) + " y=" +
              to_string(tank->y) + " turn=" + to_string(repo_.turn()));
}

vector<string> OperationEngine::apply_fire(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"id", "target"}, {"id", "target"});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    auto ident = parse_ident(args.values["id"]);
    auto target_id = parse_ident(args.values["target"]);
    if (!ident || !target_id) return fail("BAD_ARG");
    Tank *attacker = repo_.get(*ident);
    Tank *target = repo_.get(*target_id);
    if (attacker == nullptr || target == nullptr) return fail("NOT_FOUND");
    if (*ident == *target_id) return fail("SELF");
    if (!attacker->alive || !target->alive) return fail("DEAD");
    i64 distance = range_between(*attacker, *target);
    if (distance > 6) return fail("RANGE");
    RegistryState frame = repo_.snapshot();
    i64 damage = attacker->power + 2 * (6 - distance);
    target->hp = max<i64>(0, target->hp - damage);
    target->alive = target->hp > 0;
    ++attacker->shots;
    if (target->alive) attacker->score += damage;
    else {
        ++attacker->kills;
        attacker->score += 100 + target->max_hp;
    }
    repo_.advance();
    journal_.record(frame);
    return ok("OK FIRE attacker=" + *ident + " target=" + *target_id +
              " damage=" + to_string(damage) + " target_hp=" + to_string(target->hp) +
              " destroyed=" + string(target->alive ? "false" : "true") +
              " turn=" + to_string(repo_.turn()));
}

vector<string> OperationEngine::apply_filter(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"kind", "alive"}, {});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    bool has_kind = args.values.count("kind") != 0;
    bool has_alive = args.values.count("alive") != 0;
    optional<string> kind;
    if (has_kind) kind = parse_kind(args.values["kind"]);
    bool alive_only = true;
    bool valid_alive = !has_alive || parse_bool(args.values["alive"], alive_only);
    if ((has_kind && !kind) || !valid_alive || (!has_kind && !has_alive)) return fail("BAD_ARG");
    vector<const Tank *> rows = filter_tanks(repo_.all(), kind, alive_only);
    vector<string> lines;
    for (const Tank *tank : rows) lines.push_back(render_tank(*tank));
    lines.push_back("OK FILTER count=" + to_string(rows.size()));
    return lines;
}

vector<string> OperationEngine::apply_undo(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"steps"}, {"steps"});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    i64 steps = 0;
    if (!parse_int(args.values["steps"], 1, 4096, steps)) return fail("BAD_ARG");
    RegistryState state;
    if (!journal_.rewind(steps, state)) return fail("NO_HISTORY");
    repo_.restore(state);
    return ok("OK UNDO steps=" + to_string(steps) + " turn=" + to_string(repo_.turn()) +
              " tanks=" + to_string(repo_.count()));
}

vector<string> OperationEngine::apply_report(const vector<string> &tokens) {
    Args args = decode_args(tokens, {"mode", "top"}, {"mode"});
    if (!args.error.empty()) return fail(args.error);
    if (!repo_.ready()) return fail("NO_ARENA");
    string mode = args.values["mode"];
    for (char &ch : mode) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (mode == "summary") {
        if (args.values.count("top")) return fail("BAD_ARG");
        vector<string> lines = summary_lines(repo_);
        lines.push_back("OK REPORT mode=summary");
        return lines;
    }
    if (mode == "ranking") {
        i64 top = 3;
        if (args.values.count("top") && !parse_int(args.values["top"], 1, 10, top)) return fail("BAD_ARG");
        vector<const Tank *> rows = rank_tanks(repo_.all(), top);
        vector<string> lines = ranking_lines(rows);
        lines.push_back("OK REPORT mode=ranking count=" + to_string(rows.size()));
        return lines;
    }
    return fail("BAD_ARG");
}
