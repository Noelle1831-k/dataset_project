#include "app.hpp"

#include <iostream>

using namespace std;

bool handle(const vector<string> &tokens, Store &store, History &history,
            vector<string> &out) {
    const string &command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT" || command == "EXIT") {
        return false;
    }
    if (command == "ADD") {
        out.push_back(add_command(store, history, args));
    } else if (command == "UPDATE") {
        out.push_back(update_command(store, history, args));
    } else if (command == "DELETE") {
        out.push_back(delete_command(store, history, args));
    } else if (command == "GET") {
        if (args.size() != 1) {
            out.push_back("ERR ARGS");
        } else {
            int fid = 0;
            if (!parse_int_strict(args[0], fid)) {
                out.push_back("ERR NUM");
            } else if (!within_range(fid, 1, 1000000000)) {
                out.push_back("ERR RANGE");
            } else {
                bool found = false;
                string row = get_filter(store, fid, found);
                out.push_back(found ? row : "ERR NOT_FOUND");
            }
        }
    } else if (command == "LIST") {
        if (args.size() != 4) {
            out.push_back("ERR ARGS");
        } else {
            const string &category = args[0];
            const string &tag = args[1];
            int low = 0;
            int high = 0;
            if (category != "*" && !valid_token(category, 24)) {
                out.push_back("ERR TOKEN");
            } else if (tag != "*" && !valid_tag(tag)) {
                out.push_back("ERR TOKEN");
            } else if (!parse_int_strict(args[2], low) ||
                       !parse_int_strict(args[3], high)) {
                out.push_back("ERR NUM");
            } else if (!within_range(low, 0, 100) ||
                       !within_range(high, 0, 100) || low > high) {
                out.push_back("ERR RANGE");
            } else {
                vector<string> rows = list_filters(store, category, tag, low, high);
                out.insert(out.end(), rows.begin(), rows.end());
            }
        }
    } else if (command == "RANK") {
        if (args.size() != 2) {
            out.push_back("ERR ARGS");
        } else {
            int limit = 0;
            if (!parse_int_strict(args[0], limit)) {
                out.push_back("ERR NUM");
            } else if (!within_range(limit, 1, 1000000)) {
                out.push_back("ERR RANGE");
            } else if (args[1] != "*" && !valid_token(args[1], 24)) {
                out.push_back("ERR TOKEN");
            } else {
                vector<string> rows = rank_filters(store, limit, args[1]);
                out.insert(out.end(), rows.begin(), rows.end());
            }
        }
    } else if (command == "STATS") {
        if (args.size() > 1) {
            out.push_back("ERR ARGS");
        } else {
            string category = "*";
            if (args.size() == 1) {
                category = args[0];
            }
            if (category != "*" && !valid_token(category, 24)) {
                out.push_back("ERR TOKEN");
            } else {
                vector<string> rows = build_stats(store, category);
                out.insert(out.end(), rows.begin(), rows.end());
            }
        }
    } else if (command == "BATCH") {
        out.push_back(batch_command(store, history, args));
    } else if (command == "HISTORY") {
        if (args.empty()) {
            out.push_back("HISTORY " + to_string(history_count(history)));
        } else {
            out.push_back("ERR ARGS");
        }
    } else if (command == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
        } else {
            int remaining = history_undo(history, store);
            out.push_back(remaining < 0 ? "ERR NO_UNDO"
                                        : "OK UNDO " + to_string(remaining));
        }
    } else {
        out.push_back("ERR CMD");
    }
    return true;
}

int main() {
    Store store = new_store();
    History history = new_history();
    string line;
    vector<string> output;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens.size() > static_cast<size_t>(MAX_TOKENS)) {
            output.push_back("ERR ARGS");
            continue;
        }
        if (!handle(tokens, store, history, output)) {
            break;
        }
    }
    for (const string &row : output) {
        cout << row << '\n';
    }
    return 0;
}
