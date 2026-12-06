#include "app.hpp"

using namespace std;

vector<string> execute(Store &store, History &history,
                       const vector<string> &tokens) {
    string command = tokens[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    if (command == "ADD") {
        return add_book(store, history, tokens);
    } else if (command == "LOG") {
        return log_progress(store, history, tokens);
    } else if (command == "EDIT") {
        return edit_book(store, history, tokens);
    } else if (command == "DEL") {
        return delete_book(store, history, tokens);
    } else if (command == "LIST") {
        return run_list(store, tokens);
    } else if (command == "STATS") {
        return run_stats(store, history, tokens);
    } else if (command == "UNDO") {
        require_count(tokens, 1);
        return undo_state(store, history);
    }
    throw ParseError("ERR SYNTAX");
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        string first = tokens[0];
        transform(first.begin(), first.end(), first.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (tokens.size() == 1 && first == "QUIT") {
            break;
        }
        try {
            vector<string> output = execute(store, history, tokens);
            for (const string &record : output) {
                cout << record << '\n';
            }
        } catch (const ParseError &error) {
            string code = error.code;
            if (code.rfind("ERR ", 0) == 0) {
                code = code.substr(4);
            }
            cout << "ERR " << code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}
