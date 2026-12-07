#include "app.hpp"

#include <iostream>

using namespace std;

static bool known_command(const string &name) {
    return name == "INIT" || name == "DEPLOY" || name == "MOVE" ||
           name == "ENGAGE" || name == "UNDO" || name == "QUERY" ||
           name == "QUIT";
}

int main(void) {
    GameState state = create_state(1);
    History history;
    bool has_state = false;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string name = parser::upper(tokens[0]);
        vector<string> args;
        for (int i = 1; i < (int)tokens.size(); i += 1) {
            args.push_back(tokens[i]);
        }
        if (name == "QUIT") {
            cout << "BYE\n";
            return 0;
        }
        if (!known_command(name)) {
            cout << "ERR BAD_SYNTAX\n";
            continue;
        }
        if (name == "INIT") {
            if ((int)args.size() != 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            int planets = 0;
            if (!parser::parse_bounded(args[0], 1, 16, planets)) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            state = create_state(planets);
            history_reset(history);
            has_state = true;
            cout << "OK INIT " << planets << " " << state_capacity(state) << "\n";
            continue;
        }
        if (!has_state) {
            cout << "ERR STATE\n";
            continue;
        }
        if (name == "DEPLOY") {
            cout << op_deploy(state, history, args).message << "\n";
        } else if (name == "MOVE") {
            cout << op_move(state, history, args).message << "\n";
        } else if (name == "ENGAGE") {
            cout << op_engage(state, history, args).message << "\n";
        } else if (name == "UNDO") {
            if ((int)args.size() != 1) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            int steps = 0;
            if (!parser::parse_bounded(args[0], 1, 1000, steps)) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            GameState restored = state;
            if (!history_undo(history, steps, restored)) {
                cout << "ERR NO_HISTORY\n";
                continue;
            }
            state = restored;
            cout << "OK UNDO " << steps << "\n";
        } else if (name == "QUERY") {
            cout << handle_query(state, args).message << "\n";
        }
    }
    return 0;
}
