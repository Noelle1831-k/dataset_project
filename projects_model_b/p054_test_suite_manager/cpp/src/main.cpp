#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> handle(OperationEngine &engine, const string &line, bool &stop) {
    vector<string> tokens = split_words(line);
    if (tokens.empty()) {
        return {};
    }
    string command = decode_command(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "CREATE") {
        return engine.create(args);
    }
    if (command == "UPDATE") {
        return engine.update(args);
    }
    if (command == "REMOVE") {
        return engine.remove(args);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args);
    }
    if (command == "RUN") {
        if (tokens.size() != 2) {
            throw OpsError{"SYNTAX"};
        }
        vector<TestCase> cases = engine.registry.suite_cases(tokens[1]);
        if (cases.empty()) {
            throw OpsError{"EMPTY"};
        }
        vector<TestCase> plan = run_plan(cases);
        vector<string> lines;
        i64 start = 0;
        for (size_t i = 0; i < plan.size(); ++i) {
            const TestCase &item = plan[i];
            i64 end = start + item.duration_ms;
            lines.push_back("RUN " + to_string(i + 1) + " " + item.id + " p=" +
                            to_string(item.priority) + " start=" + to_string(start) +
                            " end=" + to_string(end) + " status=" + item.status +
                            " score=" + to_string(item.score()));
            start = end;
        }
        lines.push_back(format_summary(tokens[1], plan));
        return lines;
    }
    if (command == "FILTER") {
        Filters criteria = parse_filters(args);
        vector<TestCase> hits = filter_cases(engine.registry, criteria);
        vector<string> lines;
        for (const TestCase &item : hits) {
            lines.push_back("CASE " + item.id + " " + item.suite + " p=" +
                            to_string(item.priority) + " " + item.status + " " +
                            to_string(item.duration_ms) + " " + to_string(item.score()));
        }
        lines.push_back("COUNT " + to_string(hits.size()));
        return lines;
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) {
            throw OpsError{"SYNTAX"};
        }
        return format_report(engine.registry, suite_ranking(engine.registry));
    }
    return {"ERR UNKNOWN " + tokens[0]};
}

}  // namespace

int main() {
    Registry store;
    Journal log;
    OperationEngine engine(store, log);
    string line;
    while (getline(cin, line)) {
        vector<string> lines;
        bool stop = false;
        try {
            lines = handle(engine, line, stop);
        } catch (const LexError &failure) {
            lines = {"ERR " + failure.code};
        } catch (const OpsError &failure) {
            lines = {"ERR " + failure.code};
        }
        for (const string &entry : lines) {
            cout << entry << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
