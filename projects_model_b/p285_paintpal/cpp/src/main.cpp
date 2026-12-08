#include "common.hpp"

using namespace std;
using namespace engine;

CommandRouter::CommandRouter(OperationEngine& engine, StrokeSearch& search,
                             MetricsCalculator& metrics)
    : engine_(engine), search_(search), metrics_(metrics) {}

DispatchResult CommandRouter::dispatch(const vector<string>& tokens) {
    string command = uppercase_copy(tokens.empty() ? "" : tokens[0]);
    vector<string> args;
    if (!tokens.empty()) {
        args.assign(tokens.begin() + 1, tokens.end());
    }
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return {{status_code(Status::Syntax)}, true};
        }
        return {{}, true};
    }
    if (command == "ADD") {
        return {{engine_.add(args)}, false};
    }
    if (command == "UPDATE") {
        return {{engine_.update(args)}, false};
    }
    if (command == "REMOVE") {
        return {{engine_.remove(args)}, false};
    }
    if (command == "ROLLBACK") {
        return {{engine_.rollback(args)}, false};
    }
    if (command == "FILTER") {
        return {search_.execute(args), false};
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            return {{status_code(Status::Syntax)}, false};
        }
        return {metrics_.report(), false};
    }
    return {{status_code(Status::Unknown)}, false};
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    StrokeSearch search(registry);
    MetricsCalculator metrics(registry, engine);
    CommandRouter router(engine, search, metrics);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        DispatchResult result = router.dispatch(tokens);
        for (const string& output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
