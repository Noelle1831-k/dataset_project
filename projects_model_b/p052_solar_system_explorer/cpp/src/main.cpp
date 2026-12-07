#include "common.hpp"

using namespace std;
using namespace engine;

struct Route {
    bool stop = false;
    vector<string> lines;
};

static vector<string> body_names() {
    vector<string> names;
    for (const auto &entry : BODIES) names.push_back(entry.first);
    return names;
}

static vector<string> handle_report(Registry &registry, const OptMap &options) {
    allow_only(options, {"id", "sort", "order", "top", "body"});
    OptMap sort_options;
    sort_options["sort"] = options.count("sort") ? options.at("sort") : "SCIENCE";
    const string sort_key = enum_arg(sort_options, "sort", {"SCIENCE", "FUEL", "HULL", "ID"}, 7);
    OptMap order_options;
    order_options["order"] = options.count("order") ? options.at("order") : "DESC";
    const string order = enum_arg(order_options, "order", {"ASC", "DESC"}, 4);
    const i64 top_value = int_arg(options, "top", 1, 50, 3);
    const string *body_ptr = nullptr;
    string body;
    if (options.count("body") != 0) {
        body = enum_arg(options, "body", body_names(), 10);
        body_ptr = &body;
    }
    if (options.count("id") != 0) {
        const Mission *mission = registry.find(mission_id(options));
        if (mission == nullptr) throw OpError("NOT_FOUND");
        return {render_mission(*mission)};
    }
    const vector<Mission> selected = filter_missions(registry.all(), body_ptr);
    vector<string> lines = {render_summary(summarize(selected))};
    const vector<Mission> ranked = rank_missions(selected, sort_key, order == "DESC",
                                                  static_cast<size_t>(top_value));
    for (size_t index = 0; index < ranked.size(); ++index) {
        lines.push_back(render_rank(index + 1, ranked[index]));
    }
    return lines;
}

static Route dispatch(const string &command, const OptMap &options, OperationEngine &engine,
                      Registry &registry, Journal &journal) {
    if (command == "INIT") return {false, engine.init(options)};
    if (command == "MOVE") return {false, engine.move(options)};
    if (command == "SCAN") return {false, engine.scan(options)};
    if (command == "UPGRADE") return {false, engine.upgrade(options)};
    if (command == "REPORT") return {false, handle_report(registry, options)};
    if (command == "ROLLBACK") {
        allow_only(options, {"n"});
        const i64 step_value = int_arg(options, "n", 1, 100);
        const size_t steps = static_cast<size_t>(step_value);
        if (!journal.can_rollback(steps)) throw OpError("ROLLBACK");
        journal.rollback(registry, steps);
        return {false, {"OK ROLLBACK n=" + to_string(steps) + " depth=" + to_string(journal.depth()) +
                        " missions=" + to_string(registry.count())}};
    }
    throw ParseError("SYNTAX");
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            const Parsed parsed = tokenize(line);
            if (parsed.command.empty()) continue;
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                allow_only(parsed.options, {});
                return 0;
            }
            const Route route = dispatch(parsed.command, parsed.options, engine, registry, journal);
            for (const string &output : route.lines) cout << output << '\n';
        } catch (const ParseError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const OpError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR STATE\n";
        }
    }
    return 0;
}
