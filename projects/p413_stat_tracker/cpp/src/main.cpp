#include "app.hpp"

using namespace std;

vector<string> dispatch(Store &store, History &history, const string &command,
                        const vector<string> &args) {
    if (command == "INIT") {
        return vector<string>(1, reset_state(store, history, args));
    }
    if (command == "ADD") {
        return vector<string>(1, add_player(store, history, args));
    }
    if (command == "UPDATE") {
        return vector<string>(1, update_player(store, history, args));
    }
    if (command == "DEL") {
        return vector<string>(1, delete_player(store, history, args));
    }
    if (command == "UNDO") {
        return vector<string>(1, perform_undo(store, history, args));
    }
    if (command == "QUERY") {
        return query_range(store, args);
    }
    if (command == "RANK") {
        return rank_players(store, args);
    }
    if (command == "STATS") {
        return format_stats(store, args);
    }
    if (command == "QUIT") {
        if (!args.empty()) {
            throw InputError("ERR SYNTAX");
        }
        return vector<string>(1, "__QUIT__");
    }
    throw InputError("ERR SYNTAX");
}

int run() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        try {
            ParsedLine parsed;
            if (!parse_line(line, parsed)) {
                continue;
            }
            vector<string> output = dispatch(store, history, parsed.command, parsed.args);
            if (!output.empty() && output[0] == "__QUIT__") {
                break;
            }
            for (size_t index = 0; index < output.size(); ++index) {
                cout << output[index] << "\n";
            }
        } catch (const InputError &error) {
            cout << error.code << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run();
}
