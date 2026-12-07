#include "app.hpp"

vector<string> dispatch(Store &state, const vector<string> &tokens) {
    string command = upper_word(tokens[0]);
    if (command == "UNDO") {
        if ((int)tokens.size() != 1) {
            return vector<string>(1, "ERR SYNTAX");
        }
        return vector<string>(1, undo(state));
    }
    if (command == "ADD") {
        return vector<string>(1, apply_add(state, tokens));
    }
    if (command == "UPDATE") {
        return vector<string>(1, apply_update(state, tokens));
    }
    if (command == "ASSIGN") {
        return vector<string>(1, apply_assign(state, tokens));
    }
    if (command == "PROGRESS") {
        return vector<string>(1, apply_progress(state, tokens));
    }
    if (command == "DEL") {
        return vector<string>(1, apply_del(state, tokens));
    }
    if (command == "LIST") {
        return list_tasks(state, tokens);
    }
    if (command == "RANK") {
        return rank_tasks(state, tokens);
    }
    if (command == "SCHED") {
        return sched(state, tokens);
    }
    if (command == "STATS") {
        return stats(state, tokens);
    }
    return vector<string>(1, "ERR SYNTAX");
}

int main() {
    Store state = new_store();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_word(tokens[0]) == "QUIT") {
            if ((int)tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> rows = dispatch(state, tokens);
        for (size_t index = 0; index < rows.size(); index++) {
            cout << rows[index] << "\n";
        }
    }
    return 0;
}
