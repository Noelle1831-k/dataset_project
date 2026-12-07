#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> dispatch(OperationEngine &engine, Registry &registry,
                               const string &command, const Args &args) {
    if (command == "REGISTER") return {engine.registerProfile(args)};
    if (command == "UPDATE") return {engine.updateProfile(args)};
    if (command == "REMOVE") return {engine.removeProfile(args)};
    if (command == "MENTOR") return {engine.mentor(args)};
    if (command == "ROLLBACK") return {engine.rollback(args)};
    if (command == "SEARCH") return runSearch(registry, args);
    if (command == "REPORT") {
        if (!args.values.empty()) throw CommandError("SYNTAX");
        return renderReport(registry);
    }
    return {"ERR UNKNOWN"};
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine{&registry, &journal};
    vector<string> output;
    string raw;
    bool stopped = false;
    while (getline(cin, raw)) {
        if (stopped) break;
        try {
            Line line = parseLine(raw);
            if (line.blank) continue;
            if (line.command == "EXIT" || line.command == "QUIT") {
                if (!line.args.values.empty()) {
                    output.push_back("ERR SYNTAX");
                    continue;
                }
                stopped = true;
                continue;
            }
            vector<string> lines = dispatch(engine, registry, line.command, line.args);
            for (const string &text : lines) output.push_back(text);
        } catch (const CommandError &error) {
            output.push_back("ERR " + error.code);
        } catch (const exception &) {
            output.push_back("ERR BAD_ARG");
        }
    }
    for (const string &line : output) cout << line << '\n';
    return 0;
}
