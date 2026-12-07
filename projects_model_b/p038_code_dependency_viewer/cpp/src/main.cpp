#include "common.hpp"

using namespace std;
using namespace engine;

static string renderError(const CliError &error) {
    return error.detail.empty() ? "ERR " + error.code
                                : "ERR " + error.code + " " + error.detail;
}

static vector<string> routeCommand(const string &command,
                                   const vector<string> &args,
                                   OperationEngine &engine,
                                   Registry &registry) {
    if (command == "REGISTER") {
        return engine.registerCommand(args);
    }
    if (command == "UPDATE") {
        return engine.updateCommand(args);
    }
    if (command == "REMOVE") {
        return engine.removeCommand(args);
    }
    if (command == "IMPACT") {
        return scanImpact(registry, args);
    }
    if (command == "FILTER") {
        return filterNodes(registry, args);
    }
    if (command == "ROLLBACK") {
        return engine.rollbackCommand(args);
    }
    fail("UNKNOWN_CMD", command);
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR ARGS " << command << '\n';
                continue;
            }
            break;
        }
        try {
            vector<string> lines = routeCommand(command, args, engine, registry);
            for (const string &output : lines) {
                cout << output << '\n';
            }
        } catch (const CliError &error) {
            cout << renderError(error) << '\n';
        }
    }
    return 0;
}
