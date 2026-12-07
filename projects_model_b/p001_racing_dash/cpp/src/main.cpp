#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const set<string> COMMANDS = {
    "INIT", "REGISTER", "GRID", "STEP", "ATTACK", "UNDO", "REPORT"
};

bool has_unknown(const map<string, string> &args,
                 initializer_list<const char *> allowed)
{
    set<string> keys;
    for (const char *key : allowed) {
        keys.insert(key);
    }
    for (const auto &entry : args) {
        if (keys.count(entry.first) == 0) {
            return true;
        }
    }
    return false;
}

bool has_missing(const map<string, string> &args,
                 initializer_list<const char *> required)
{
    for (const char *key : required) {
        if (args.count(key) == 0) {
            return true;
        }
    }
    return false;
}

string handle_report(OperationEngine &engine, const map<string, string> &args)
{
    string view = args.count("view") != 0 ? args.at("view") : "state";
    if (view == "state") {
        if (has_unknown(args, {"view"})) {
            return "ERR BAD_ARG";
        }
        return met_render_state(engine.race(), engine.registry(),
                                engine.history_size());
    }
    if (view == "stats") {
        if (has_unknown(args, {"view"})) {
            return "ERR BAD_ARG";
        }
        vector<Car *> cars = engine.registry().all_cars();
        if (cars.empty()) {
            return "ERR NO_CARS";
        }
        return met_render_stats(cars);
    }
    if (view != "standings") {
        return "ERR BAD_ARG";
    }
    if (has_unknown(args, {"view", "status", "min_energy", "sort", "top"})) {
        return "ERR BAD_ARG";
    }
    string status = "";
    if (args.count("status") != 0) {
        status = args.at("status");
        for (char &ch : status) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (status != "ACTIVE" && status != "FINISHED" && status != "RETIRED") {
            return "ERR BAD_ARG";
        }
    }
    i64 min_energy = 0;
    i64 top_k = 0;
    if (lex_parse_int(args.count("min_energy") ? args.at("min_energy") : "0",
                      0, 100, min_energy) != Status::Ok ||
        lex_parse_int(args.count("top") ? args.at("top") : "20", 1, 20,
                      top_k) != Status::Ok) {
        return "ERR BAD_ARG";
    }
    string mode = args.count("sort") ? args.at("sort") : "total";
    for (char &ch : mode) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (mode != "total" && mode != "energy" && mode != "laps" &&
        mode != "name") {
        return "ERR BAD_ARG";
    }
    vector<Car *> ranked = srch_leaderboard(
        engine.registry().all_cars(), status, min_energy, mode,
        static_cast<size_t>(top_k));
    return met_render_standings(ranked, static_cast<size_t>(top_k));
}

string dispatch(OperationEngine &engine, const string &command,
                const map<string, string> &args)
{
    if (COMMANDS.count(command) == 0) {
        return "ERR UNKNOWN_COMMAND";
    }
    if (command == "INIT") {
        if (has_unknown(args, {"track", "laps"})) return "ERR BAD_ARG";
        if (has_missing(args, {"track", "laps"})) return "ERR MISSING_ARG";
        bool ok = false;
        string track = lex_valid_name(args.at("track"), 1, 16, ok);
        i64 laps = 0;
        if (!ok || lex_parse_int(args.at("laps"), 1, 9, laps) != Status::Ok) {
            return "ERR BAD_ARG";
        }
        if (engine.race().initialized) return "ERR ALREADY_INIT";
        return engine.init_race(track, laps);
    }
    if (command == "REGISTER") {
        if (has_unknown(args, {"car", "name", "power", "grip"})) {
            return "ERR BAD_ARG";
        }
        if (has_missing(args, {"car", "name", "power", "grip"})) {
            return "ERR MISSING_ARG";
        }
        bool id_ok = false;
        bool name_ok = false;
        string car_id = lex_valid_id(args.at("car"), id_ok);
        string name = lex_valid_name(args.at("name"), 1, 16, name_ok);
        i64 power = 0;
        i64 grip = 0;
        if (!id_ok || !name_ok ||
            lex_parse_int(args.at("power"), 40, 100, power) != Status::Ok ||
            lex_parse_int(args.at("grip"), 20, 90, grip) != Status::Ok) {
            return "ERR BAD_ARG";
        }
        return engine.register_car(car_id, name, power, grip);
    }
    if (command == "GRID") {
        if (has_unknown(args, {"car", "lane"})) return "ERR BAD_ARG";
        if (has_missing(args, {"car", "lane"})) return "ERR MISSING_ARG";
        bool id_ok = false;
        string car_id = lex_valid_id(args.at("car"), id_ok);
        i64 lane = 0;
        if (!id_ok || lex_parse_int(args.at("lane"), 1, 4, lane) != Status::Ok) {
            return "ERR BAD_ARG";
        }
        return engine.grid(car_id, lane);
    }
    if (command == "STEP") {
        if (has_unknown(args, {"n"})) return "ERR BAD_ARG";
        if (has_missing(args, {"n"})) return "ERR MISSING_ARG";
        i64 ticks = 0;
        if (lex_parse_int(args.at("n"), 1, 50, ticks) != Status::Ok) {
            return "ERR BAD_ARG";
        }
        return engine.step(ticks);
    }
    if (command == "ATTACK") {
        if (has_unknown(args, {"car", "target"})) return "ERR BAD_ARG";
        if (has_missing(args, {"car", "target"})) return "ERR MISSING_ARG";
        bool attacker_ok = false;
        bool target_ok = false;
        string attacker = lex_valid_id(args.at("car"), attacker_ok);
        string target = lex_valid_id(args.at("target"), target_ok);
        if (!attacker_ok || !target_ok) return "ERR BAD_ARG";
        return engine.attack(attacker, target);
    }
    if (command == "UNDO") {
        if (has_unknown(args, {"n"})) return "ERR BAD_ARG";
        i64 steps = 0;
        if (lex_parse_int(args.count("n") ? args.at("n") : "1", 1, 20,
                          steps) != Status::Ok) {
            return "ERR BAD_ARG";
        }
        return engine.undo(steps);
    }
    return handle_report(engine, args);
}

}

int main()
{
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed = lex_decode(line);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            break;
        }
        cout << dispatch(engine, parsed.command, parsed.args) << '\n';
    }
    return 0;
}
