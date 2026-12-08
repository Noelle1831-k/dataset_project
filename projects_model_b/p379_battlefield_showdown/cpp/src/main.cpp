#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct DispatchResult {
    vector<string> lines;
    bool stop;
};

const vector<string> &team_choices() {
    static const vector<string> choices{"ALPHA", "BETA"};
    return choices;
}

const vector<string> &weapon_choices() {
    static const vector<string> choices{"RIFLE", "SMG", "SNIPER", "SHOTGUN"};
    return choices;
}

const vector<string> &tactic_choices() {
    static const vector<string> choices{"ASSAULT", "COVER", "FLANK"};
    return choices;
}

const vector<string> &zone_choices() {
    static const vector<string> choices{"ALPHA", "BRAVO", "CHARLIE"};
    return choices;
}

const vector<string> &status_choices() {
    static const vector<string> choices{"ACTIVE", "DOWN"};
    return choices;
}

const vector<string> &sort_choices() {
    static const vector<string> choices{"ID", "HP", "DAMAGE", "KILLS",
                                        "ARMOR", "SCORE"};
    return choices;
}

vector<string> handle_units(Registry &repo,
                            const map<string, string> &args) {
    string team_text;
    string error;
    if (!lex_read_enum(args, "team", team_choices(), false, "", team_text,
                       error)) {
        return {error};
    }
    string status_text;
    if (!lex_read_enum(args, "status", status_choices(), false, "",
                       status_text, error)) {
        return {error};
    }
    string weapon_text;
    if (!lex_read_enum(args, "weapon", weapon_choices(), false, "",
                       weapon_text, error)) {
        return {error};
    }
    i64 min_hp = 0;
    bool use_min_hp = args.count("min_hp") != 0;
    if (!lex_read_int(args, "min_hp", 0, 1000, false, 0, min_hp, error)) {
        return {error};
    }
    string sort_key;
    if (!lex_read_enum(args, "sort", sort_choices(), false, "ID", sort_key,
                       error)) {
        return {error};
    }
    string order;
    if (!lex_read_enum(args, "order", {"ASC", "DESC"}, false, "ASC", order,
                       error)) {
        return {error};
    }
    i64 limit = 50;
    if (!lex_read_int(args, "limit", 1, 100, false, 50, limit, error)) {
        return {error};
    }
    UnitFilter filter;
    if (!team_text.empty()) {
        filter.use_team = true;
        team_from_text(team_text, filter.team);
    }
    if (!status_text.empty()) {
        filter.use_status = true;
        status_from_text(status_text, filter.status);
    }
    if (!weapon_text.empty()) {
        filter.use_weapon = true;
        weapon_from_text(weapon_text, filter.weapon);
    }
    if (use_min_hp) {
        filter.use_min_hp = true;
        filter.min_hp = min_hp;
    }
    vector<Unit> kept = search_filter(repo.all_units(), filter);
    kept = search_sort(kept, sort_key, order == "DESC");
    if (static_cast<size_t>(limit) < kept.size()) {
        kept.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    for (const Unit &unit : kept) {
        lines.push_back(met_format_unit(unit));
    }
    lines.push_back("COUNT view=UNITS n=" + to_string(kept.size()));
    return lines;
}

vector<string> handle_query(Registry &repo, OperationEngine &engine,
                            const map<string, string> &args) {
    string error = lex_ensure_keys(args,
        {"view", "team", "status", "weapon", "min_hp", "sort", "order",
         "limit"});
    if (!error.empty()) {
        return {error};
    }
    string view;
    if (!lex_read_enum(args, "view", {"STATE", "UNITS", "TEAM", "ZONES"},
                       true, "", view, error)) {
        return {error};
    }
    if (view == "STATE") {
        if (args.size() != 1) {
            return {"ERR ARG"};
        }
        return {engine.status_line()};
    }
    if (view == "ZONES") {
        if (args.size() != 1) {
            return {"ERR ARG"};
        }
        vector<string> lines;
        for (const string &name : {"ALPHA", "BRAVO", "CHARLIE"}) {
            const Zone &zone = repo.zone(name);
            lines.push_back("ZONE name=" + name + " pressure="
                            + to_string(zone.pressure) + " holder="
                            + zone.holder);
        }
        return lines;
    }
    if (view == "TEAM") {
        string team_text;
        if (!lex_read_enum(args, "team", team_choices(), false, "",
                           team_text, error)) {
            return {error};
        }
        if (args.size() > 2) {
            return {"ERR ARG"};
        }
        if (team_text.empty()) {
            return {met_format_team(repo, Team::Alpha),
                    met_format_team(repo, Team::Beta)};
        }
        Team team = Team::None;
        team_from_text(team_text, team);
        return {met_format_team(repo, team)};
    }
    return handle_units(repo, args);
}

vector<string> handle_report(Registry &repo,
                             const map<string, string> &args) {
    string error = lex_ensure_keys(args, {"metric", "limit"});
    if (!error.empty()) {
        return {error};
    }
    if (repo.size() == 0) {
        return {"ERR EMPTY"};
    }
    string metric;
    if (!lex_read_enum(args, "metric", sort_choices(), false, "DAMAGE",
                       metric, error)) {
        return {error};
    }
    i64 limit = 5;
    if (!lex_read_int(args, "limit", 1, 20, false, 5, limit, error)) {
        return {error};
    }
    return met_report(repo, metric, limit);
}

DispatchResult dispatch(Registry &repo, OperationEngine &engine,
                        const string &verb,
                        const map<string, string> &args) {
    string error;
    if (verb == "EXIT" || verb == "QUIT") {
        return {args.empty() ? vector<string>{} : vector<string>{"ERR ARG"},
                true};
    }
    if (verb == "INIT") {
        error = lex_ensure_keys(args, {"unit", "team", "weapon", "hp",
                                       "armor"});
        if (!error.empty()) return {{error}, false};
        string callsign;
        if (!lex_read_callsign(args, "unit", callsign, error)) {
            return {{error}, false};
        }
        string team_text;
        if (!lex_read_enum(args, "team", team_choices(), true, "",
                           team_text, error)) {
            return {{error}, false};
        }
        string weapon_text;
        if (!lex_read_enum(args, "weapon", weapon_choices(), true, "",
                           weapon_text, error)) {
            return {{error}, false};
        }
        i64 hp = 300;
        if (!lex_read_int(args, "hp", 100, 1000, false, 300, hp, error)) {
            return {{error}, false};
        }
        i64 armor = 20;
        if (!lex_read_int(args, "armor", 0, 80, false, 20, armor, error)) {
            return {{error}, false};
        }
        Team team = Team::None;
        Weapon weapon = Weapon::None;
        team_from_text(team_text, team);
        weapon_from_text(weapon_text, weapon);
        OpResult result = engine.initialize(callsign, team, weapon, hp, armor);
        if (result.status == Status::Ok) return {result.lines, false};
        return {{status_code(result.status)}, false};
    }
    if (verb == "ENGAGE") {
        error = lex_ensure_keys(args, {"attacker", "target", "tactic"});
        if (!error.empty()) return {{error}, false};
        string attacker;
        if (!lex_read_callsign(args, "attacker", attacker, error)) {
            return {{error}, false};
        }
        string target;
        if (!lex_read_callsign(args, "target", target, error)) {
            return {{error}, false};
        }
        string tactic_text;
        if (!lex_read_enum(args, "tactic", tactic_choices(), false,
                           "ASSAULT", tactic_text, error)) {
            return {{error}, false};
        }
        Tactic tactic = Tactic::Assault;
        tactic_from_text(tactic_text, tactic);
        OpResult result = engine.engage(attacker, target, tactic);
        if (result.status == Status::Ok) return {result.lines, false};
        return {{status_code(result.status)}, false};
    }
    if (verb == "SECURE") {
        error = lex_ensure_keys(args, {"unit", "zone"});
        if (!error.empty()) return {{error}, false};
        string callsign;
        if (!lex_read_callsign(args, "unit", callsign, error)) {
            return {{error}, false};
        }
        string zone;
        if (!lex_read_enum(args, "zone", zone_choices(), true, "", zone,
                           error)) {
            return {{error}, false};
        }
        OpResult result = engine.secure(callsign, zone);
        if (result.status == Status::Ok) return {result.lines, false};
        return {{status_code(result.status)}, false};
    }
    if (verb == "ROLLBACK") {
        error = lex_ensure_keys(args, {"steps"});
        if (!error.empty()) return {{error}, false};
        i64 steps = 0;
        if (!lex_read_int(args, "steps", 1, 64, true, 0, steps, error)) {
            return {{error}, false};
        }
        OpResult result = engine.rollback(steps);
        if (result.status == Status::Ok) return {result.lines, false};
        return {{status_code(result.status)}, false};
    }
    if (verb == "QUERY") return {handle_query(repo, engine, args), false};
    if (verb == "REPORT") return {handle_report(repo, args), false};
    return {{"ERR UNKNOWN_CMD"}, false};
}

int run_cli() {
    Registry repo;
    Journal journal;
    OperationEngine engine(repo, journal);
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        LexResult parsed = lex_parse(line);
        if (!parsed.ok) {
            output.push_back(parsed.code);
            continue;
        }
        if (parsed.verb.empty()) {
            continue;
        }
        DispatchResult result = dispatch(repo, engine, parsed.verb,
                                         parsed.args);
        output.insert(output.end(), result.lines.begin(), result.lines.end());
        if (result.stop) {
            break;
        }
    }
    for (const string &entry : output) {
        cout << entry << '\n';
    }
    return 0;
}
}  // namespace

int main() {
    return run_cli();
}
