#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static Result parse_report(const Token& token, OperationEngine& engine) {
    if (!only_keys(token, {"mode", "id", "role", "min_skill", "max_salary", "max_load", "min_perf", "top", "metric"})) {
        return {Status::Syntax, {}};
    }
    if (token.kv.count("mode") == 0) return {Status::BadArg, {}};
    const string& mode = token.kv.at("mode");
    size_t extras = token.keys.size() - 1;
    if (mode == "summary") {
        if (extras > 0) return {Status::Syntax, {}};
        return engine.report_summary();
    }
    if (mode == "employee") {
        if (extras != 1 || token.kv.count("id") == 0) return {Status::BadArg, {}};
        auto eid = parse_id(token.kv.at("id"));
        if (!eid) return {Status::BadArg, {}};
        return engine.report_employee(*eid);
    }
    if (mode == "filter") {
        FilterSpec spec;
        if (token.kv.count("role") != 0) {
            auto role = parse_role(token.kv.at("role"));
            if (!role) return {Status::BadArg, {}};
            spec.has_role = true;
            spec.role = *role;
        }
        struct RangeDef { const char* key; i64 low; i64 high; bool* present; i64* target; };
        RangeDef defs[] = {
            {"min_skill", 0, 100, &spec.has_min_skill, &spec.min_skill},
            {"max_salary", 10, 1000, &spec.has_max_salary, &spec.max_salary},
            {"max_load", 0, 100, &spec.has_max_load, &spec.max_load},
            {"min_perf", 0, 100, &spec.has_min_perf, &spec.min_perf},
        };
        for (const RangeDef& def : defs) {
            auto found = token.kv.find(def.key);
            if (found == token.kv.end()) continue;
            i64 value = 0;
            if (!parse_int(found->second, def.low, def.high, value)) return {Status::Range, {}};
            def.present[0] = true;
            def.target[0] = value;
        }
        return engine.report_filter(spec);
    }
    if (mode == "leader") {
        if (extras > 2) return {Status::BadArg, {}};
        for (const string& key : token.keys) {
            if (key != "mode" && key != "top" && key != "metric") return {Status::BadArg, {}};
        }
        LeaderSpec spec;
        if (token.kv.count("top") != 0 && !parse_int(token.kv.at("top"), 1, 20, spec.top)) {
            return {Status::Range, {}};
        }
        if (token.kv.count("metric") != 0) spec.metric = token.kv.at("metric");
        if (spec.metric != "skill" && spec.metric != "perf" && spec.metric != "sat") {
            return {Status::BadArg, {}};
        }
        return engine.report_leader(spec);
    }
    return {Status::BadArg, {}};
}

static Result dispatch(OperationEngine& engine, const Token& token) {
    const string& cmd = token.command;
    if (cmd == "INIT") {
        if (!only_keys(token, {"budget", "capacity"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"budget", "capacity"})) return {Status::BadArg, {}};
        i64 budget = 0;
        i64 capacity = 0;
        if (!parse_int(token.kv.at("budget"), 100, 999999, budget) ||
            !parse_int(token.kv.at("capacity"), 1, 500, capacity)) return {Status::Range, {}};
        return engine.initialize(budget, capacity);
    }
    if (cmd == "HIRE") {
        if (!only_keys(token, {"id", "role", "skill", "salary"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"id", "role", "skill", "salary"})) return {Status::BadArg, {}};
        auto eid = parse_id(token.kv.at("id"));
        auto role = parse_role(token.kv.at("role"));
        if (!eid || !role) return {Status::BadArg, {}};
        i64 skill = 0;
        i64 salary = 0;
        if (!parse_int(token.kv.at("skill"), 0, 100, skill) ||
            !parse_int(token.kv.at("salary"), 10, 1000, salary)) return {Status::Range, {}};
        return engine.hire(*eid, *role, skill, salary);
    }
    if (cmd == "TRAIN") {
        if (!only_keys(token, {"id", "points"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"id", "points"})) return {Status::BadArg, {}};
        auto eid = parse_id(token.kv.at("id"));
        if (!eid) return {Status::BadArg, {}};
        i64 points = 0;
        if (!parse_int(token.kv.at("points"), 1, 20, points)) return {Status::Range, {}};
        return engine.train(*eid, points);
    }
    if (cmd == "ASSIGN") {
        if (!only_keys(token, {"id", "task", "load"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"id", "task", "load"})) return {Status::BadArg, {}};
        auto eid = parse_id(token.kv.at("id"));
        auto task = parse_task(token.kv.at("task"));
        if (!eid || !task) return {Status::BadArg, {}};
        i64 load = 0;
        if (!parse_int(token.kv.at("load"), 0, 100, load)) return {Status::Range, {}};
        return engine.assign(*eid, *task, load);
    }
    if (cmd == "REVIEW") {
        if (!only_keys(token, {"id", "rating"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"id", "rating"})) return {Status::BadArg, {}};
        auto eid = parse_id(token.kv.at("id"));
        if (!eid) return {Status::BadArg, {}};
        i64 rating = 0;
        if (!parse_int(token.kv.at("rating"), 0, 100, rating)) return {Status::Range, {}};
        return engine.review(*eid, rating);
    }
    if (cmd == "ROLLBACK") {
        if (!only_keys(token, {"steps"})) return {Status::Syntax, {}};
        if (!require_keys(token, {"steps"})) return {Status::BadArg, {}};
        i64 steps = 0;
        if (!parse_int(token.kv.at("steps"), 1, 50, steps)) return {Status::Range, {}};
        return engine.rollback(steps);
    }
    if (cmd == "REPORT") return parse_report(token, engine);
    return {Status::Syntax, {}};
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed = parse_line(line);
        if (parsed.kind == ParsedLine::Kind::Blank) continue;
        if (parsed.kind == ParsedLine::Kind::Error) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.token.command == "EXIT") {
            if (!parsed.token.keys.empty()) cout << "ERR SYNTAX\n";
            break;
        }
        Result result = dispatch(engine, parsed.token);
        if (result.status == Status::Ok) {
            for (const string& output : result.lines) cout << output << '\n';
        } else {
            cout << "ERR " << status_code(result.status) << '\n';
        }
    }
    return 0;
}
