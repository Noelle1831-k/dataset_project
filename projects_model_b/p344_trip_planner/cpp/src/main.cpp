#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::dispatch(OperationEngine& engine, const string& command,
                                const vector<string>& args) {
    if (command == "REGISTER") return {engine.register_route(args)};
    if (command == "UPDATE") return {engine.update_route(args)};
    if (command == "REMOVE") return {engine.remove_route(args)};
    if (command == "ROLLBACK") return {engine.rollback(args)};
    if (command == "FILTER") return filter_routes(engine.registry, args);
    if (command == "PLAN") return plan_trip(engine.registry, args);
    if (command == "REPORT") {
        if (!args.empty()) return {"ERR SYNTAX"};
        return {build_report(engine.registry)};
    }
    return {"ERR COMMAND"};
}

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = lex_split(raw);
        if (tokens.empty()) continue;
        string command = tokens[0];
        transform(command.begin(), command.end(), command.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (command == "EXIT" || command == "QUIT") break;
        vector<string> args(tokens.begin() + 1, tokens.end());
        for (const string& line : dispatch(engine, command, args)) {
            cout << line << "\n";
        }
    }
    return 0;
}
