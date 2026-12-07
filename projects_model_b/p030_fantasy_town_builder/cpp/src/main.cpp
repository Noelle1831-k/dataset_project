#include "common.hpp"

using namespace std;
using namespace engine;

static const map<string, set<string>> kArgs = {
    {"INIT", {"gold", "mana", "wood", "pop", "happy"}},
    {"BUILD", {"id", "type", "x", "y", "tier"}},
    {"UPGRADE", {"id"}},
    {"DEMOLISH", {"id"}},
    {"STEP", {"n"}},
    {"UNDO", {"n"}},
};
static const map<string, set<string>> kReportArgs = {
    {"summary", {}},
    {"inspect", {"id"}},
    {"list", {"type", "tier", "sort", "order", "limit"}},
    {"leaderboard", {"limit"}},
    {"stats", {}},
};

static string lower_text(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

static bool read_int_arg(const map<string, string>& args, const string& name, i64 fallback,
                         i64 low, i64 high, i64& out) {
    auto found = args.find(name);
    if (found == args.end()) {
        out = fallback;
        return true;
    }
    if (!lex_int(found->second, out) || out < low || out > high) {
        return false;
    }
    return true;
}

static vector<string> route_report(const map<string, string>& args, Engine& engine) {
    string mode = "summary";
    auto mode_it = args.find("mode");
    if (mode_it != args.end()) {
        mode = lower_text(mode_it->second);
    }
    auto schema = kReportArgs.find(mode);
    if (schema == kReportArgs.end()) {
        return {"ERR BAD_MODE mode=" + mode};
    }
    set<string> allowed = schema->second;
    allowed.insert("mode");
    string error;
    if (!lex_extra(args, allowed, error)) {
        return {error};
    }
    if (mode == "summary") {
        return {Metrics::summary(engine.registry, engine.state)};
    }
    if (mode == "stats") {
        return {Metrics::statistics(engine.registry.all())};
    }
    if (mode == "inspect") {
        auto id_it = args.find("id");
        if (id_it == args.end()) {
            return {"ERR ARG_MISSING key=id"};
        }
        string id;
        if (!lex_id(id_it->second, id)) {
            return {"ERR BAD_VALUE"};
        }
        const Building* item = engine.registry.find(id);
        if (item == nullptr) {
            return {"ERR NOT_FOUND id=" + id};
        }
        return {Metrics::inspect(*item)};
    }
    i64 limit = 0;
    const i64 fallback = mode == "leaderboard" ? 5 : 50;
    if (!read_int_arg(args, "limit", fallback, 1, 100, limit)) {
        return {"ERR BAD_VALUE"};
    }
    if (mode == "leaderboard") {
        vector<Building> rows = SearchOps::leaderboard(engine.registry, limit);
        vector<string> lines;
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back(Metrics::rank_row(static_cast<i64>(index + 1), rows[index]));
        }
        lines.push_back("COUNT n=" + to_string(rows.size()));
        return lines;
    }
    string type = "all";
    auto type_it = args.find("type");
    if (type_it != args.end()) {
        if (lower_text(type_it->second) == "all") {
            type = "all";
        } else if (!lex_type(type_it->second, type)) {
            return {"ERR BAD_VALUE"};
        }
    }
    i64 tier = 0;
    if (!read_int_arg(args, "tier", 0, 0, 3, tier)) {
        return {"ERR BAD_VALUE"};
    }
    string sort_key = "value";
    string order = "desc";
    auto sort_it = args.find("sort");
    auto order_it = args.find("order");
    if (sort_it != args.end()) sort_key = lower_text(sort_it->second);
    if (order_it != args.end()) order = lower_text(order_it->second);
    if (sort_key != "id" && sort_key != "tier" && sort_key != "value") {
        return {"ERR BAD_VALUE"};
    }
    if (order != "asc" && order != "desc") {
        return {"ERR BAD_VALUE"};
    }
    vector<Building> rows = SearchOps::ordered(
        SearchOps::filtered(engine.registry, type, tier), sort_key, order == "desc");
    if (static_cast<size_t>(limit) < rows.size()) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(Metrics::list_row(static_cast<i64>(index + 1), rows[index]));
    }
    lines.push_back("COUNT n=" + to_string(rows.size()));
    return lines;
}

static vector<string> dispatch(const string& command, const map<string, string>& args,
                               Engine& engine) {
    if (command != "REPORT") {
        string error;
        if (!lex_extra(args, kArgs.at(command), error)) {
            return {error};
        }
    }
    if (command == "INIT") return engine.reset(args);
    if (command == "BUILD") return engine.build(args);
    if (command == "UPGRADE") return engine.upgrade(args);
    if (command == "DEMOLISH") return engine.demolish(args);
    if (command == "STEP") return engine.step(args);
    if (command == "UNDO") return engine.undo(args);
    return route_report(args, engine);
}

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        Line line = lex_split(raw);
        if (line.command.empty()) {
            continue;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            return 0;
        }
        map<string, string> args;
        if (!lex_pairs(line.tokens, args)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (kArgs.find(line.command) == kArgs.end() && line.command != "REPORT") {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        if (!engine.ready && line.command != "INIT") {
            cout << "ERR NOT_INITIALIZED\n";
            continue;
        }
        for (const string& output : dispatch(line.command, args, engine)) {
            cout << output << '\n';
        }
    }
    return 0;
}
