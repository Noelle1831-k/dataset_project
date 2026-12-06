#include "app.hpp"

using namespace std;

namespace {

vector<string> make_report(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return vector<string>{"ERR ARGS"};
    }
    const string &song_id = args[0];
    if (!parser::valid_id(song_id)) {
        return vector<string>{"ERR ID"};
    }
    Song *song = store.find(song_id);
    if (song == nullptr) {
        return vector<string>{"ERR NO_SONG"};
    }
    int limit = 0;
    if (!parser::positive_int(args[1], limit) || limit > 20) {
        return vector<string>{"ERR RANGE"};
    }
    return analytics::build_report(*song, limit);
}

vector<string> dispatch(const string &line, Store &store, History &history) {
    vector<string> fields = parser::split_fields(line);
    if (fields.empty()) {
        return vector<string>();
    }
    string command = parser::upper_ascii(fields[0]);
    vector<string> args(fields.begin() + 1, fields.end());
    if (command == "CREATE") {
        return vector<string>{mutations::create_song(store, history, args)};
    }
    if (command == "ADD") {
        return vector<string>{mutations::add_line(store, history, args)};
    }
    if (command == "SET") {
        return vector<string>{mutations::update_line(store, history, args)};
    }
    if (command == "DEL") {
        return vector<string>{mutations::remove_line(store, history, args)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return vector<string>{"ERR ARGS"};
        }
        return vector<string>{history.undo(store)};
    }
    if (command == "SHOW") {
        return query::show(store, args);
    }
    if (command == "REPORT") {
        return make_report(store, args);
    }
    return vector<string>{"ERR CMD"};
}

}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> fields = parser::split_fields(line);
        if (fields.empty()) {
            continue;
        }
        if (parser::upper_ascii(fields[0]) == "QUIT") {
            break;
        }
        vector<string> output = dispatch(line, store, history);
        for (size_t index = 0; index < output.size(); index += 1) {
            cout << output[index] << '\n';
        }
    }
    return 0;
}
