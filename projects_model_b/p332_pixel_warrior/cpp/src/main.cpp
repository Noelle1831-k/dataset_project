#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> handle_filter(OperationEngine &game, const Args &args) {
    if (!game.armed()) {
        return {"ERR NO_RUN"};
    }
    if (!lex_exactly(args, {}, {"min_hp", "status", "sort", "limit"})) {
        return {"ERR BAD_ARG"};
    }
    FilterSpec spec;
    if (!srch_parse_filter(args, spec)) {
        return {"ERR BAD_ARG"};
    }
    vector<const Enemy *> picked = srch_select(game.registry(), spec);
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(static_cast<i64>(picked.size())));
    for (size_t i = 0; i < picked.size(); i += 1) {
        const Enemy *enemy = picked[i];
        lines.push_back("ENEMY id=" + to_string(enemy->id) + " name=" + enemy->name +
                        " hp=" + to_string(enemy->hp) + " max=" + to_string(enemy->max_hp) +
                        " def=" + to_string(enemy->def) +
                        " alive=" + (enemy->alive ? "1" : "0") +
                        " dmg=" + to_string(enemy->damage));
    }
    return lines;
}

vector<string> handle_report(OperationEngine &game, const Args &args) {
    if (!game.armed()) {
        return {"ERR NO_RUN"};
    }
    if (!args.empty()) {
        return {"ERR BAD_ARG"};
    }
    vector<const Enemy *> ranked = srch_leaderboard(game.registry(), 3);
    return met_report(game.state(), game.registry(), ranked);
}

vector<string> route(OperationEngine &game, const ParsedLine &parsed) {
    const string &command = parsed.command;
    if (command == "INIT") {
        return game.handle_init(parsed.args);
    }
    if (command == "ENGAGE") {
        return game.handle_engage(parsed.args);
    }
    if (command == "UPGRADE") {
        return game.handle_upgrade(parsed.args);
    }
    if (command == "ROLLBACK") {
        return game.handle_rollback(parsed.args);
    }
    if (command == "FILTER") {
        return handle_filter(game, parsed.args);
    }
    if (command == "REPORT") {
        return handle_report(game, parsed.args);
    }
    return {"ERR UNKNOWN_CMD"};
}

}  // namespace

int main() {
    OperationEngine game;
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed = lex_split(line);
        if (parsed.empty) {
            continue;
        }
        if (parsed.bad_syntax) {
            cout << "ERR BAD_SYNTAX\n";
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            i64 score = game.armed() ? game.state().score : 0;
            i64 kills = game.armed() ? game.state().kills : 0;
            cout << "BYE score=" << score << " kills=" << kills << "\n";
            break;
        }
        vector<string> out = route(game, parsed);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
