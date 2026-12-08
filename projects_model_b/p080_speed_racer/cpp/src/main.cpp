#include "common.hpp"
using namespace std;
using namespace engine;

static const unordered_map<string, pair<vector<string>, vector<string>>> ARITY = {
    {"REGISTER", {{"id", "vehicle", "speed", "accel", "handling"}, {}}},
    {"TUNE", {{"id", "setup"}, {}}},
    {"RACE", {{"track", "weather"}, {}}},
    {"FILTER", {{}, {"vehicle", "min_speed"}}},
    {"LEADERBOARD", {{"top"}, {}}},
    {"REPORT", {{"id"}, {}}},
    {"ROLLBACK", {{"steps"}, {}}},
};

vector<string> evaluate_command(Registry &registry, Journal &journal,
                                const string &verb,
                                const map<string, string> &args) {
    if (verb == "REGISTER" || verb == "TUNE" || verb == "RACE") {
        vector<Racer> before = registry.snapshot();
        vector<string> lines = verb == "REGISTER" ? ops_register(registry, args)
            : verb == "TUNE" ? ops_tune(registry, args) : ops_race(registry, args);
        bool changed = verb == "RACE" ? lines[0].rfind("RACE ", 0) == 0
                                      : lines[0].rfind("OK ", 0) == 0;
        if (changed) journal.record(verb, before);
        return lines;
    }
    if (verb == "FILTER") return srch_filter(registry, args);
    if (verb == "LEADERBOARD") {
        i64 top = 0;
        if (!lex_parse_int(args.at("top"), 1, 20, top)) return {"ERR ARG"};
        return srch_leaderboard(registry, top);
    }
    if (verb == "REPORT") {
        string id;
        if (!lex_valid_id(args.at("id"), id)) return {"ERR ARG"};
        return met_report(registry, id);
    }
    if (verb == "ROLLBACK") {
        i64 steps = 0;
        if (!lex_parse_int(args.at("steps"), 1, 64, steps)) return {"ERR ARG"};
        if (journal.size() == 0) return {"ERR EMPTY"};
        int restored = journal.rollback(registry, static_cast<int>(steps));
        if (restored < 0) return {"ERR ARG"};
        return {"OK ROLLBACK " + to_string(steps) + " restored=" + to_string(restored)};
    }
    return {"ERR UNKNOWN"};
}

int main() {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        CommandLine command;
        string error;
        if (!lex_parse_line(line, command, error)) {
            if (!error.empty()) cout << "ERR " << error << '\n';
            continue;
        }
        if (command.verb == "EXIT" || command.verb == "QUIT") break;
        auto arity = ARITY.find(command.verb);
        if (arity == ARITY.end()) {
            cout << "ERR UNKNOWN\n";
            continue;
        }
        if (!lex_require_keys(command.args, arity->second.first, arity->second.second)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines = evaluate_command(registry, journal, command.verb, command.args);
        for (const string &output : lines) cout << output << '\n';
    }
    return 0;
}
