#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {

void required(const map<string, string>& args, const vector<string>& keys) {
    if (args.size() != keys.size()) {
        throw Error("ARG");
    }
    for (const string& key : keys) {
        if (args.find(key) == args.end()) {
            throw Error("ARG");
        }
    }
}

void parse_init(OperationEngine& engine, const map<string, string>& args) {
    required(args, {"name", "budget", "target"});
    if (!domain::valid_token(args.at("name"), 16)) {
        throw Error("ARG");
    }
    i64 budget = lexer::decode_int(args.at("budget"), 0, 1000000);
    i64 target = lexer::decode_int(args.at("target"), 1, 1000);
    cout << engine.init(args.at("name"), budget, target) << '\n';
}

void parse_register(OperationEngine& engine, const map<string, string>& args) {
    required(args, {"id", "sector", "priority", "cost"});
    if (!domain::valid_token(args.at("id"), 12) ||
        !domain::valid_sector(args.at("sector"))) {
        throw Error("ARG");
    }
    i64 priority = lexer::decode_int(args.at("priority"), 1, 5);
    i64 cost = lexer::decode_int(args.at("cost"), 1, 100000);
    cout << engine.register_plan(args.at("id"), args.at("sector"), priority, cost) << '\n';
}

void parse_act(OperationEngine& engine, const map<string, string>& args) {
    required(args, {"id", "amount"});
    if (!domain::valid_token(args.at("id"), 12)) {
        throw Error("ARG");
    }
    i64 amount = lexer::decode_int(args.at("amount"), 1, 1000000);
    cout << engine.act(args.at("id"), amount) << '\n';
}

void parse_undo(OperationEngine& engine, const map<string, string>& args) {
    i64 steps = 1;
    if (args.find("steps") != args.end()) {
        steps = lexer::decode_int(args.at("steps"), 1, 1000);
    }
    cout << engine.undo(steps) << '\n';
}

void evaluate(OperationEngine& engine, const map<string, string>& args) {
    if (!engine.state.initialized) {
        throw Error("STATE");
    }
    vector<Plan*> selected = engine.state.registry.ordered();
    if (args.find("id") != args.end()) {
        const string& pid = args.at("id");
        if (!domain::valid_token(pid, 12)) {
            throw Error("ARG");
        }
        Plan* plan = engine.state.registry.get(pid);
        if (plan == nullptr) {
            throw Error("NOT_FOUND");
        }
        selected = {plan};
    }
    metrics::Rollup rollup = metrics::score_rollup(selected);
    i64 done = 0;
    for (Plan* plan : selected) {
        if (domain::plan_status(*plan) == "complete") {
            ++done;
        }
    }
    i64 victory = engine.state.registry.completed_count() >=
                  static_cast<size_t>(engine.state.target) ? 1 : 0;
    cout << "EVAL count=" << selected.size() << " done=" << done
         << " target=" << engine.state.target << " victory=" << victory
         << " mean=" << rollup.mean << " median=" << rollup.median
         << " p90=" << rollup.p90 << '\n';
    vector<Plan*> ranked = search::sort_plans(selected, "score");
    for (Plan* plan : ranked) {
        cout << metrics::render_score(*plan) << '\n';
    }
}

void query(OperationEngine& engine, const map<string, string>& args) {
    if (!engine.state.initialized) {
        throw Error("STATE");
    }
    string sector = args.find("sector") == args.end() ? "" : args.at("sector");
    if (!sector.empty() && !domain::valid_sector(sector)) {
        throw Error("ARG");
    }
    i64 minimum = args.find("min_score") == args.end()
        ? 0 : lexer::decode_int(args.at("min_score"), 0, 10000);
    string mode = args.find("sort") == args.end() ? "score" : args.at("sort");
    if (mode != "score" && mode != "progress" && mode != "id") {
        throw Error("ARG");
    }
    i64 limit = args.find("top") == args.end()
        ? 100 : lexer::decode_int(args.at("top"), 1, 100);
    search::RankResult result = search::rank_plans(
        engine.state.registry.ordered(), sector, minimum, mode, limit);
    cout << "QUERY matched=" << result.matched.size() << " shown="
         << result.shown.size() << " sort=" << mode << " top=" << limit << '\n';
    for (size_t index = 0; index < result.shown.size(); ++index) {
        Plan* plan = result.shown[index];
        cout << "RESULT rank=" << (index + 1) << " id=" << plan->pid
             << " score=" << domain::score_plan(*plan)
             << " progress=" << plan->progress
             << " status=" << domain::plan_status(*plan) << '\n';
    }
}

void describe(OperationEngine& engine, const map<string, string>& args) {
    if (!args.empty()) {
        throw Error("ARG");
    }
    if (!engine.state.initialized) {
        throw Error("STATE");
    }
    cout << "STATE name=" << engine.state.name << " turn=" << engine.state.turn
         << " budget=" << engine.state.budget << " target=" << engine.state.target
         << " plans=" << engine.state.registry.size() << " done="
         << engine.state.registry.completed_count() << '\n';
    for (Plan* plan : engine.state.registry.ordered()) {
        cout << metrics::render_state(*plan) << '\n';
    }
}

void dispatch(OperationEngine& engine, const ParsedLine& line) {
    const vector<string>& parts = line.parts;
    if (line.command == "INIT") {
        parse_init(engine, lexer::parse_args(parts, {"name", "budget", "target"}));
    } else if (line.command == "REGISTER") {
        parse_register(engine, lexer::parse_args(parts, {"id", "sector", "priority", "cost"}));
    } else if (line.command == "ACT") {
        parse_act(engine, lexer::parse_args(parts, {"id", "amount"}));
    } else if (line.command == "UNDO") {
        parse_undo(engine, lexer::parse_args(parts, {"steps"}));
    } else if (line.command == "EVAL") {
        evaluate(engine, lexer::parse_args(parts, {"id"}));
    } else if (line.command == "QUERY") {
        query(engine, lexer::parse_args(parts, {"sector", "min_score", "sort", "top"}));
    } else if (line.command == "STATE") {
        describe(engine, lexer::parse_args(parts, {}));
    } else {
        throw Error("UNKNOWN");
    }
}

}

int engine::run() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            optional<ParsedLine> line = lexer::parse_line(raw);
            if (!line.has_value()) {
                continue;
            }
            if (line->command == "EXIT" || line->command == "QUIT") {
                if (!line->parts.empty()) {
                    throw Error("ARG");
                }
                break;
            }
            dispatch(engine, *line);
        } catch (const Error& error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}

int main() {
    return engine::run();
}
