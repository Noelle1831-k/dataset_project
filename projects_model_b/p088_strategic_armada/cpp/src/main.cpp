#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(const string &command, const vector<string> &args,
                               const Registry &registry, OperationEngine &engine) {
    if (command == "REGISTER") return engine.register_ship(args);
    if (command == "UPGRADE") return engine.upgrade_ship(args);
    if (command == "DEPLOY") return engine.deploy_ship(args);
    if (command == "ENGAGE") return engine.engage(args);
    if (command == "ROLLBACK") return engine.rollback(args);
    if (command == "FILTER") return apply_filter(registry, args);
    if (command == "REPORT") {
        if (!args.empty()) throw EngineError("SYNTAX");
        return evaluate_metrics(registry, engine);
    }
    throw EngineError("SYNTAX");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        string command;
        vector<string> args;
        split_command(tokens, command, args);
        if (command == "EXIT" || command == "QUIT") { cout << "BYE\n"; break; }
        try {
            vector<string> lines = dispatch(command, args, registry, engine);
            for (const string &output : lines) cout << output << "\n";
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}
