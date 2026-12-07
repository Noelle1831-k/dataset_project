#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine& engine, const string& command,
                               const vector<string>& args) {
    if (command == "ACCOUNT") return engine.account(args);
    if (command == "RECORD") return engine.record(args);
    if (command == "UPDATE") return engine.update(args);
    if (command == "REMOVE") return engine.remove(args);
    if (command == "ROLLBACK") return engine.rollback(args);
    if (command == "FILTER") return engine.filter(args);
    if (command == "REPORT") return engine.report(args);
    return {"ERR UNKNOWN"};
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    OperationEngine engine(registry);
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> args;
        if (!tokenize(line, command, args)) continue;
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) cout << "ERR SYNTAX\n";
            break;
        }
        for (const string& output : dispatch(engine, command, args)) {
            cout << output << '\n';
        }
    }
    return 0;
}
