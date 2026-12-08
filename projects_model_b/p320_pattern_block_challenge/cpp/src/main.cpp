#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(Game& game, const string& command, const Args& args) {
    if (command == "INIT") return {actionInit(game, args)};
    if (command == "PLACE") return {actionPlace(game, args)};
    if (command == "MOVE") return {actionMove(game, args)};
    if (command == "REMOVE") return {actionRemove(game, args)};
    if (command == "UNDO") {
        if (!game.initialized) throw LexError("NO_INIT");
        return {undo(game, args)};
    }
    if (command == "REPORT") {
        if (!game.initialized) throw LexError("NO_INIT");
        QueryResult result = queryReport(game, args);
        return renderReport(game, result.rows, result.hint, result.empty);
    }
    throw LexError("CMD");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Game game;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        try {
            optional<Parsed> parsed = tokenizeLine(line);
            if (!parsed.has_value()) continue;
            if (parsed->command == "EXIT" || parsed->command == "QUIT") {
                noArgs(parsed->args);
                break;
            }
            for (const string& rendered : dispatch(game, parsed->command, parsed->args)) {
                output.push_back(rendered);
            }
        } catch (const LexError& error) {
            output.push_back("ERR " + error.code);
        } catch (...) {
            output.push_back("ERR ARG");
        }
    }
    for (const string& rendered : output) cout << rendered << '\n';
    return 0;
}
