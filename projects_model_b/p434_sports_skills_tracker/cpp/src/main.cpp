#include "common.hpp"
using namespace std;
using namespace engine;

static bool only_key(const unordered_map<string, string> &kv, const string &key) {
    return kv.size() == 1 && kv.count(key) == 1;
}

vector<string> route(OperationEngine &engine, const string &command, const vector<string> &tokens) {
    if (command == "REGISTER") return engine.register_skill(tokens);
    if (command == "LOG") return engine.log_skill(tokens);
    if (command == "UPDATE") return engine.update_skill(tokens);
    if (command == "REMOVE") return engine.remove_skill(tokens);
    if (command == "ROLLBACK") return engine.rollback(tokens);
    if (command == "FILTER") {
        unordered_map<string, string> kv;
        if (!split_kv(tokens, kv)) return {"ERR SYNTAX"};
        for (const auto &entry : kv) {
            if (entry.first != "sport" && entry.first != "level" &&
                entry.first != "min" && entry.first != "sort") return {"ERR SYNTAX"};
        }
        FilterSpec spec;
        if (kv.count("sport") != 0) {
            if (!valid_atom(kv["sport"])) return {"ERR ARG"};
            spec.sport = kv["sport"];
        }
        if (kv.count("level") != 0) {
            i64 value = 0;
            if (!bounded_int(kv["level"], 1, 5, value)) return {"ERR ARG"};
            spec.level = value;
        }
        if (kv.count("min") != 0) {
            i64 value = 0;
            if (!bounded_int(kv["min"], 0, 10000, value)) return {"ERR ARG"};
            spec.minimum = value;
        }
        if (kv.count("sort") != 0) spec.order = kv["sort"];
        if (spec.order != "mastery" && spec.order != "id" && spec.order != "reps") return {"ERR ARG"};
        return render_filtered(engine.registry().all(), spec);
    }
    if (command == "LEADERBOARD") {
        i64 limit = 5;
        if (!tokens.empty()) {
            unordered_map<string, string> kv;
            if (!split_kv(tokens, kv) || !only_key(kv, "k")) return {"ERR SYNTAX"};
            if (!bounded_int(kv["k"], 1, 100, limit)) return {"ERR ARG"};
        }
        return render_leaderboard(engine.registry().all(), limit);
    }
    return {"ERR COMMAND"};
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trim(raw);
        if (line.empty()) continue;
        pair<string, vector<string>> parsed = decode_command(line);
        if (parsed.first == "EXIT" || parsed.first == "QUIT") break;
        vector<string> output = route(engine, parsed.first, parsed.second);
        for (const string &item : output) cout << item << '\n';
    }
    return 0;
}
