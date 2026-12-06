#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<string> dispatch(App &state, const vector<string> &tokens) {
    string command = upper_copy(tokens[0]);
    if (command == "ADD") {
        return vector<string>{add_component(state, tokens)};
    }
    if (command == "UPDATE") {
        return vector<string>{update_component(state, tokens)};
    }
    if (command == "DELETE") {
        return vector<string>{delete_component(state, tokens)};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        return vector<string>{undo(state)};
    }
    if (command == "SHOW") {
        return show_command(state, tokens);
    }
    if (command == "TOP") {
        return top_command(state, tokens);
    }
    if (command == "STATS") {
        return stats_command(state, tokens);
    }
    return vector<string>{"ERR SYNTAX"};
}

int main() {
    App state = new_state();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> output = dispatch(state, tokens);
        for (const string &entry : output) {
            cout << entry << '\n';
        }
    }
    return 0;
}
