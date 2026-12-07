#include "app.hpp"

int dispatch(Store &st, const vector<string> &tokens, string &result) {
    string command = tokens[0];
    for (size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[i])));
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        result = st.cmd_init(args);
        return 0;
    }
    if (command == "QUIT") {
        return 1;
    }
    if (st.n_players == 0) {
        result = "ERR NO_INIT";
        return 0;
    }
    if (command == "PLACE") {
        result = cmd_place(st, args);
    } else if (command == "REMOVE") {
        result = cmd_remove(st, args);
    } else if (command == "PATTERN") {
        result = cmd_pattern(st, args);
    } else if (command == "UNDO") {
        result = cmd_undo(st, args);
    } else if (command == "QUERY") {
        result = cmd_query(st, args);
    } else if (command == "RANK") {
        result = cmd_rank(st, args);
    } else if (command == "STATS") {
        result = cmd_stats(st, args);
    } else if (command == "STATE") {
        result = cmd_state(st, args);
    } else {
        result = "ERR UNKNOWN_CMD";
    }
    return 0;
}

void emit(const string &text) {
    if (text.empty()) {
        return;
    }
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find('\n', start);
        if (end == string::npos) {
            cout << text.substr(start) << "\n";
            break;
        }
        cout << text.substr(start, end - start) << "\n";
        start = end + 1;
    }
}

int main(void) {
    Store st;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string result;
        int status = dispatch(st, tokens, result);
        if (status == 1) {
            break;
        }
        emit(result);
    }
    return 0;
}
