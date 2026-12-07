#include "app.hpp"

using namespace std;

static string uppercase(string text) {
    for (size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            text[index] = static_cast<char>(ch - 32);
        }
    }
    return text;
}

int main(void) {
    State state = create_state();
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = uppercase(tokens[0]);
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "QUIT") {
            break;
        }
        vector<string> output;
        if (command == "INIT") {
            output = command_init(args, state, history);
        } else if (command == "ADD") {
            output = command_add(args, state, history);
        } else if (command == "UPDATE") {
            output = command_update(args, state, history);
        } else if (command == "SHOT") {
            output = command_shot(args, state, history);
        } else if (command == "UNDO") {
            if (args.size() != 1) {
                output = {"ERR ARGS"};
            } else {
                int steps = 0;
                if (!parse_integer(args[0], steps)) {
                    output = {"ERR ARGS"};
                } else if (steps < 1) {
                    output = {"ERR RANGE"};
                } else if (!history_restore(history, state, steps)) {
                    output = {"ERR HISTORY"};
                } else {
                    string notice = "OK UNDO " + to_string(steps);
                    notice += " score=" + to_string(state.score);
                    notice += " ammo=" + to_string(state.ammo);
                    notice += " alert=" + to_string(state.alert);
                    notice += " failed=" + to_string(state.failed);
                    output = {notice};
                }
            }
        } else if (command == "QUERY") {
            output = command_query(args, state);
        } else if (command == "STATS") {
            output = command_stats(args, state);
        } else {
            output = {"ERR CMD"};
        }
        for (const string &item : output) {
            cout << item << "\n";
        }
    }
    return 0;
}
