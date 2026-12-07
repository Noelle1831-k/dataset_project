#include "app.hpp"

using namespace std;

vector<string> handle_command(FileStore &store, History &history, const vector<string> &args) {
    string command = args[0];
    vector<string> rest(args.begin() + 1, args.end());
    if (command == "ADD") {
        return vector<string>{add_file(store, history, rest)};
    }
    if (command == "UPDATE") {
        return vector<string>{update_file(store, history, rest)};
    }
    if (command == "DELETE") {
        return vector<string>{delete_file(store, history, rest)};
    }
    if (command == "UNDO") {
        if (!rest.empty()) {
            return vector<string>{"ERR SYNTAX"};
        }
        HistoryAction action;
        if (!history.undo(store, action)) {
            return vector<string>{"ERR EMPTY"};
        }
        return vector<string>{"OK UNDO " + action.kind + " " + to_string(action.record.id)};
    }
    if (command == "LIST") {
        if (rest.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        ll low = 0;
        ll high = 0;
        if (!parse_size(rest[0], low) || !parse_size(rest[1], high)) {
            return vector<string>{"ERR ARG"};
        }
        if (low > high) {
            return vector<string>{"ERR RANGE"};
        }
        return format_list(store, low, high);
    }
    if (command == "DUPS") {
        if (rest.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!valid_kind(rest[0])) {
            return vector<string>{"ERR ARG"};
        }
        return format_duplicates(store.all(), rest[0]);
    }
    if (command == "STATS") {
        if (!rest.empty()) {
            return vector<string>{"ERR SYNTAX"};
        }
        return stats_lines(store);
    }
    return vector<string>{"ERR CMD"};
}

int main() {
    FileStore store;
    History history;
    string line;
    while (getline(cin, line)) {
        istringstream stream(line);
        vector<string> args;
        string token;
        while (stream >> token) {
            args.push_back(token);
        }
        if (args.empty()) {
            continue;
        }
        if (args[0] == "QUIT") {
            if (args.size() > 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> output = handle_command(store, history, args);
        for (const string &item : output) {
            cout << item << "\n";
        }
    }
    return 0;
}
