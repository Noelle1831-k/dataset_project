#include "app.hpp"

using namespace std;

static vector<string> dispatch(GameState &state, History &history, const string &verb,
                               const vector<string> &args) {
    if (verb == "INIT") {
        history_clear(history);
        return vector<string>{cmd_init(state, args)};
    }
    if (verb == "UNDO") {
        state = history_undo(history);
        return vector<string>{undo_line(state)};
    }
    if (verb == "LIST") {
        return cmd_list(state, args);
    }
    if (verb == "STATS") {
        return vector<string>{cmd_stats(state, args)};
    }
    if (!is_mutating(verb)) {
        throw CmdError("CMD");
    }
    history_record(history, state);
    try {
        if (verb == "SPAWN") {
            return vector<string>{cmd_spawn(state, args)};
        }
        if (verb == "ATTACK") {
            return vector<string>{cmd_attack(state, args)};
        }
        return vector<string>{cmd_tick(state, args)};
    } catch (const CmdError &err) {
        history_drop_last(history);
        throw;
    }
}

int main(void) {
    GameState state;
    reset_state(state, 1, 1, 1, 1);
    History history;
    string line;
    while (getline(cin, line)) {
        string verb;
        vector<string> args = split_args(line, verb);
        if (verb.empty()) {
            continue;
        }
        if (verb == "QUIT") {
            break;
        }
        if (!is_known_verb(verb)) {
            cout << "ERR CMD" << "\n";
            continue;
        }
        try {
            vector<string> lines = dispatch(state, history, verb, args);
            for (size_t index = 0; index < lines.size(); index += 1) {
                cout << lines[index] << "\n";
            }
        } catch (const CmdError &err) {
            cout << "ERR " << err.code << "\n";
        }
    }
    return 0;
}
