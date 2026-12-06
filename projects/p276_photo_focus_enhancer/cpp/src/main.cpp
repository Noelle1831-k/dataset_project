#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

string handle_command(const ParsedLine &line, Store &store) {
    const string &cmd = line.command;
    const vector<string> &args = line.args;
    if (cmd == "LOAD") {
        if (args.size() != 4) {
            return "ERR ARGS";
        }
        vector<string> tail(args.begin() + 1, args.end());
        vector<long long> values;
        if (!parse_ints(tail, 3, values)) {
            return "ERR INT";
        }
        return load_image(store, args[0], static_cast<int>(values[0]),
                          static_cast<int>(values[1]), static_cast<int>(values[2]));
    }
    if (cmd == "SET") {
        if (args.size() != 4) {
            return "ERR ARGS";
        }
        vector<string> tail(args.begin() + 1, args.end());
        vector<long long> values;
        if (!parse_ints(tail, 3, values)) {
            return "ERR INT";
        }
        return set_pixel(store, args[0], static_cast<int>(values[0]),
                         static_cast<int>(values[1]), static_cast<int>(values[2]));
    }
    if (cmd == "ENHANCE") {
        if (args.size() != 3) {
            return "ERR ARGS";
        }
        vector<string> tail(args.begin() + 1, args.end());
        vector<long long> values;
        if (!parse_ints(tail, 2, values)) {
            return "ERR INT";
        }
        return enhance_image(store, args[0], static_cast<int>(values[0]),
                             static_cast<int>(values[1]));
    }
    if (cmd == "UNDO") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        return undo_last(store, args[0]);
    }
    if (cmd == "SCAN") {
        if (args.size() != 3) {
            return "ERR ARGS";
        }
        vector<string> tail(args.begin() + 1, args.end());
        vector<long long> values;
        if (!parse_ints(tail, 2, values)) {
            return "ERR INT";
        }
        return scan_range(store, args[0], static_cast<int>(values[0]),
                          static_cast<int>(values[1]));
    }
    if (cmd == "STATS") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        return stats_command(store, args[0]);
    }
    if (cmd == "RANK") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        vector<long long> values;
        if (!parse_ints(args, 1, values)) {
            return "ERR INT";
        }
        return rank_images(store, static_cast<int>(values[0]));
    }
    return "ERR UNKNOWN";
}

int main() {
    Store store;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed;
        if (!parse_line(line, parsed)) {
            continue;
        }
        if (parsed.command == "QUIT") {
            break;
        }
        output.push_back(handle_command(parsed, store));
    }
    for (const string &entry : output) {
        cout << entry << "\n";
    }
    return 0;
}
