#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> kMetrics = {"priority", "duration", "start", "slack"};

static pair<int, TaskPatch> decode_update(const map<string, string> &pairs) {
    require_keys(pairs, {"id"});
    TaskPatch patch;
    auto it = pairs.find("title");
    if (it != pairs.end()) {
        patch.has_title = true;
        patch.title = parse_title(it->second);
    }
    if ((it = pairs.find("priority")) != pairs.end()) {
        patch.has_priority = true;
        patch.priority = static_cast<int>(parse_int(it->second, 1, 5));
    }
    if ((it = pairs.find("duration")) != pairs.end()) {
        patch.has_duration = true;
        patch.duration = static_cast<int>(parse_int(it->second, 5, 480));
        if (patch.duration % 5 != 0) throw ParseError{"E_VALUE"};
    }
    if ((it = pairs.find("window")) != pairs.end()) {
        patch.has_window = true;
        pair<int, int> span = parse_window(it->second);
        patch.window_start = span.first;
        patch.window_end = span.second;
    }
    if ((it = pairs.find("category")) != pairs.end()) {
        patch.has_category = true;
        patch.category = parse_enum(it->second, {"WORK", "LEARN", "HEALTH", "PERSONAL"});
    }
    if ((it = pairs.find("status")) != pairs.end()) {
        patch.has_status = true;
        patch.status = parse_enum(it->second, {"ACTIVE", "DONE"});
    }
    if (!patch.has_title && !patch.has_priority && !patch.has_duration &&
        !patch.has_window && !patch.has_category && !patch.has_status) {
        throw ParseError{"E_ARGS"};
    }
    return {static_cast<int>(parse_int(pairs.at("id"), 1, 999999)), patch};
}

static FilterSpec decode_filter(const map<string, string> &pairs) {
    FilterSpec spec;
    auto it = pairs.find("category");
    if (it != pairs.end()) {
        spec.has_category = true;
        spec.category = parse_enum(it->second, {"WORK", "LEARN", "HEALTH", "PERSONAL"});
    }
    if ((it = pairs.find("status")) != pairs.end()) {
        spec.has_status = true;
        spec.status = parse_enum(it->second, {"ACTIVE", "DONE"});
    }
    if ((it = pairs.find("priority")) != pairs.end()) {
        spec.has_priority = true;
        spec.priority = static_cast<int>(parse_int(it->second, 1, 5));
    }
    if ((it = pairs.find("priority_min")) != pairs.end()) {
        spec.has_priority_min = true;
        spec.priority_min = static_cast<int>(parse_int(it->second, 1, 5));
    }
    if ((it = pairs.find("priority_max")) != pairs.end()) {
        spec.has_priority_max = true;
        spec.priority_max = static_cast<int>(parse_int(it->second, 1, 5));
    }
    if ((it = pairs.find("min_slack")) != pairs.end()) {
        spec.has_min_slack = true;
        spec.min_slack = static_cast<int>(parse_int(it->second, 0, 1440));
    }
    if ((it = pairs.find("window")) != pairs.end()) {
        spec.has_window = true;
        pair<int, int> span = parse_window(it->second);
        spec.window_start = span.first;
        spec.window_end = span.second;
    }
    return spec;
}

static Task build_task(const map<string, string> &pairs) {
    require_keys(pairs, {"id", "title", "priority", "duration", "window", "category"});
    Task task;
    task.id = static_cast<int>(parse_int(pairs.at("id"), 1, 999999));
    task.title = parse_title(pairs.at("title"));
    task.priority = static_cast<int>(parse_int(pairs.at("priority"), 1, 5));
    task.duration = static_cast<int>(parse_int(pairs.at("duration"), 5, 480));
    pair<int, int> span = parse_window(pairs.at("window"));
    task.window_start = span.first;
    task.window_end = span.second;
    task.category = parse_enum(pairs.at("category"), {"WORK", "LEARN", "HEALTH", "PERSONAL"});
    auto it = pairs.find("status");
    task.status = it == pairs.end() ? "ACTIVE" : parse_enum(it->second, {"ACTIVE", "DONE"});
    validate_task(task);
    if (task.duration % 5 != 0) throw ParseError{"E_VALUE"};
    return task;
}

static vector<string> dispatch(const Parsed &parsed, Registry &registry, JournalLog &journal,
                                OperationEngine &engine) {
    const string &cmd = parsed.command;
    const auto &pairs = parsed.pairs;
    if (cmd == "EXIT" || cmd == "QUIT") return {"__STOP__"};
    if (cmd == "REGISTER") return engine.register_task(build_task(pairs)).lines;
    if (cmd == "UPDATE") {
        pair<int, TaskPatch> decoded = decode_update(pairs);
        return engine.update(decoded.first, decoded.second).lines;
    }
    if (cmd == "REMOVE") {
        require_keys(pairs, {"id"});
        return engine.remove(static_cast<int>(parse_int(pairs.at("id"), 1, 999999))).lines;
    }
    if (cmd == "ROLLBACK") {
        require_keys(pairs, {"steps"});
        return journal.rollback(static_cast<int>(parse_int(pairs.at("steps"), 1, 1000000000))).lines;
    }
    if (cmd == "FILTER") {
        FilterSpec spec = decode_filter(pairs);
        if (spec.has_priority_min && spec.has_priority_max && spec.priority_min > spec.priority_max) {
            return {"ERR E_VALUE"};
        }
        vector<Task> found = filter_tasks(registry.all_tasks(), spec);
        vector<string> lines;
        for (const Task &task : found) lines.push_back(render_task(task));
        lines.push_back("COUNT n=" + to_string(found.size()));
        return lines;
    }
    if (cmd == "LEADERBOARD") {
        require_keys(pairs, {"metric"});
        string metric = parse_enum(pairs.at("metric"), kMetrics);
        int count = pairs.count("k") ? static_cast<int>(parse_int(pairs.at("k"), 1, 10)) : 5;
        string category = pairs.count("category") ?
            parse_enum(pairs.at("category"), {"WORK", "LEARN", "HEALTH", "PERSONAL"}) : "";
        string status = pairs.count("status") ?
            parse_enum(pairs.at("status"), {"ACTIVE", "DONE"}) : "";
        vector<Task> ranked = leaderboard(registry.all_tasks(), metric, count, category, status);
        vector<string> lines;
        for (size_t i = 0; i < ranked.size(); ++i) {
            lines.push_back(render_rank(static_cast<int>(i) + 1, ranked[i], metric,
                                        metric_value(ranked[i], metric)));
        }
        lines.push_back("COUNT n=" + to_string(ranked.size()));
        return lines;
    }
    if (cmd == "REPORT") return {report_line(registry.all_tasks())};
    return {"ERR E_SYNTAX"};
}

int main() {
    Registry registry;
    JournalLog journal(registry);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        Parsed parsed = lexer_tokenize(line);
        if (parsed.blank) continue;
        if (!parsed.error.empty()) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        vector<string> output;
        try {
            output = dispatch(parsed, registry, journal, engine);
        } catch (const ParseError &exc) {
            output = {"ERR " + exc.code};
        } catch (const std::exception &) {
            output = {"ERR E_VALUE"};
        }
        if (!output.empty() && output[0] == "__STOP__") break;
        for (const string &text : output) cout << text << '\n';
    }
    return 0;
}
