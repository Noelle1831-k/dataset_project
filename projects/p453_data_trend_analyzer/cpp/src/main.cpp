#include "app.hpp"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

namespace app {

static string handle_create(const vector<string> &tokens, Store &store, History &undo) {
    if (tokens.size() != 4) {
        return "ERR ARG_COUNT";
    }
    int ident = parse_int(tokens[1], 1, 1000000);
    string name = parse_name(tokens[2]);
    vector<int> values = parse_values(tokens[3]);
    string error = create_series(store, ident, name, values);
    if (!error.empty()) {
        return "ERR " + error;
    }
    undo.push_create(ident);
    ostringstream output;
    output << "OK CREATE " << ident << " " << values.size();
    return output.str();
}

static string handle_set(const vector<string> &tokens, Store &store, History &undo) {
    if (tokens.size() != 4) {
        return "ERR ARG_COUNT";
    }
    int ident = parse_int(tokens[1], 1, 1000000);
    int pos = parse_int(tokens[2], 0, MAX_POINTS);
    int value = parse_int(tokens[3], -1000000, 1000000);
    SetInfo info;
    string error;
    if (!set_value(store, ident, pos, value, info, error)) {
        return "ERR " + error;
    }
    undo.push_set(ident, info);
    Series *series = store.find(ident);
    ostringstream output;
    output << "OK SET " << ident << " " << series->length();
    return output.str();
}

static string handle_delete(const vector<string> &tokens, Store &store, History &undo) {
    if (tokens.size() != 2) {
        return "ERR ARG_COUNT";
    }
    int ident = parse_int(tokens[1], 1, 1000000);
    Series removed;
    string error;
    if (!delete_series(store, ident, removed, error)) {
        return "ERR " + error;
    }
    undo.push_delete(removed);
    ostringstream output;
    output << "OK DELETE " << ident;
    return output.str();
}

static string handle_trend(const vector<string> &tokens, Store &store) {
    if (tokens.size() != 2 && tokens.size() != 3) {
        return "ERR ARG_COUNT";
    }
    int ident = parse_int(tokens[1], 1, 1000000);
    const Series *series = store.find(ident);
    if (series == nullptr) {
        return "ERR NOT_FOUND";
    }
    size_t window = series->length();
    if (tokens.size() == 3) {
        window = static_cast<size_t>(parse_int(tokens[2], 2, MAX_POINTS));
    }
    if (window < 2 || window > series->length()) {
        return "ERR RANGE";
    }
    Trend trend = trend_metrics(*series, window);
    ostringstream output;
    output << "OK TREND " << ident << " " << series->name
           << " window=" << trend.window << " first=" << trend.first
           << " last=" << trend.last << " delta=" << trend.delta
           << " dir=" << (trend.dir == DIR_UP ? "UP" :
                          trend.dir == DIR_DOWN ? "DOWN" : "FLAT")
           << " score=" << trend.score << " vol=" << trend.vol;
    return output.str();
}

static string handle_rank(const vector<string> &tokens, Store &store) {
    if (tokens.size() != 3) {
        return "ERR ARG_COUNT";
    }
    size_t limit = static_cast<size_t>(parse_int(tokens[1], 1, 512));
    int direction = direction_from_text(tokens[2]);
    if (direction < 0) {
        return "ERR BAD_DIR";
    }
    vector<RankEntry> entries = rank_entries(store, static_cast<Direction>(direction),
                                             limit);
    ostringstream output;
    output << "OK RANK " << tokens[2] << " " << entries.size();
    for (size_t index = 0; index < entries.size(); index += 1) {
        output << "\n" << format_row(index + 1, entries[index]);
    }
    return output.str();
}

static string handle_stats(const vector<string> &tokens, Store &store) {
    if (tokens.size() != 1) {
        return "ERR ARG_COUNT";
    }
    Stats stat = statistics(store);
    ostringstream output;
    output << "OK STATS series=" << stat.series << " points=" << stat.points
           << " mean_len=" << stat.mean_len << " median_last=" << stat.median
           << " up=" << stat.up << " down=" << stat.down << " flat=" << stat.flat
           << " best=" << stat.best << " best_score=" << stat.best_score;
    return output.str();
}

static string dispatch(const vector<string> &tokens, Store &store, History &undo) {
    const string &command = tokens[0];
    if (command == "CREATE") {
        return handle_create(tokens, store, undo);
    }
    if (command == "SET") {
        return handle_set(tokens, store, undo);
    }
    if (command == "DELETE") {
        return handle_delete(tokens, store, undo);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR ARG_COUNT";
        }
        string error;
        int count = 0;
        if (!undo.undo(store, error, count)) {
            return "ERR " + error;
        }
        ostringstream output;
        output << "OK UNDO " << count;
        return output.str();
    }
    if (command == "TREND") {
        return handle_trend(tokens, store);
    }
    if (command == "RANK") {
        return handle_rank(tokens, store);
    }
    if (command == "STATS") {
        return handle_stats(tokens, store);
    }
    return "ERR UNKNOWN_COMMAND";
}

static int run() {
    Store store;
    History undo;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        string output;
        try {
            output = dispatch(tokens, store, undo);
        } catch (const ParseError &error) {
            output = "ERR " + error.code();
        } catch (...) {
            output = "ERR INTERNAL";
        }
        cout << output << "\n";
    }
    return 0;
}

}  // namespace app

int main() {
    return app::run();
}
