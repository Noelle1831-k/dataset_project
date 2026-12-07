#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> &allowedFor(const string &cmd) {
    static const vector<string> addKeys = {"id", "pri", "dur", "due", "tag"};
    static const vector<string> updateKeys = {"id", "pri", "dur", "due", "tag"};
    static const vector<string> removeKeys = {"id"};
    static const vector<string> planKeys = {"budget"};
    static const vector<string> filterKeys = {"pri_min", "due_max", "tag"};
    static const vector<string> rollbackKeys = {"steps"};
    static const vector<string> emptyKeys;
    if (cmd == "ADD") {
        return addKeys;
    }
    if (cmd == "UPDATE") {
        return updateKeys;
    }
    if (cmd == "REMOVE") {
        return removeKeys;
    }
    if (cmd == "PLAN") {
        return planKeys;
    }
    if (cmd == "FILTER") {
        return filterKeys;
    }
    if (cmd == "ROLLBACK") {
        return rollbackKeys;
    }
    return emptyKeys;
}

bool known(const string &cmd) {
    return cmd == "ADD" || cmd == "UPDATE" || cmd == "REMOVE" || cmd == "PLAN"
        || cmd == "FILTER" || cmd == "REPORT" || cmd == "ROLLBACK";
}

}  // namespace

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        const string cmd = commandOf(tokens);
        if (cmd == "EXIT" || cmd == "QUIT") {
            break;
        }
        if (!known(cmd)) {
            cout << renderError("UNKNOWN", cmd) << "\n";
            continue;
        }
        const vector<string> rest(tokens.begin() + 1, tokens.end());
        if (cmd == "REPORT") {
            if (!rest.empty()) {
                cout << renderError("BAD_ARG", "argc REPORT") << "\n";
                continue;
            }
            vector<string> lines;
            reportLines(engine.registry().all(), &lines);
            for (const auto &text : lines) {
                cout << text << "\n";
            }
            continue;
        }
        PairSet args = parsePairs(rest, allowedFor(cmd));
        if (!args.ok) {
            cout << renderError("BAD_ARG", args.error) << "\n";
            continue;
        }
        if (cmd == "FILTER") {
            FilterSpec spec;
            string error;
            if (!decodeFilter(args, &spec, &error)) {
                cout << renderError("BAD_ARG", error) << "\n";
                continue;
            }
            const vector<Task> hits = filterTasks(engine.registry().all(), spec);
            vector<string> lines;
            renderFilter(hits, &lines);
            for (const auto &text : lines) {
                cout << text << "\n";
            }
            continue;
        }
        Outcome result;
        if (cmd == "ADD") {
            result = engine.add(args);
        } else if (cmd == "UPDATE") {
            result = engine.update(args);
        } else if (cmd == "REMOVE") {
            result = engine.remove(args);
        } else if (cmd == "PLAN") {
            result = engine.plan(args);
        } else {
            result = engine.rollback(args);
        }
        if (!result.ok) {
            cout << renderError(result.code, "") << "\n";
        } else {
            for (const auto &text : result.lines) {
                cout << text << "\n";
            }
        }
    }
    return 0;
}
