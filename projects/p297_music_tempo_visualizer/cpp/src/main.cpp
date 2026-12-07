#include "app.hpp"

using namespace std;

static string dispatch(Store &store, History &history, const vector<string> &tokens) {
    string cmd = command_of(tokens);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "LOAD" || cmd == "SAMPLE" || cmd == "SET" || cmd == "DEL") {
        Outcome result;
        if (cmd == "LOAD") {
            result = do_load(store, args);
        } else if (cmd == "SAMPLE") {
            result = do_sample(store, args);
        } else if (cmd == "SET") {
            result = do_set(store, args);
        } else {
            result = do_del(store, args);
        }
        if (!result.ok) {
            return "ERR " + result.code;
        }
        history_push(history, result.inverse);
        return result.text;
    }
    if (cmd == "QUERY") {
        if (args.size() != 3) {
            return "ERR E_ARG";
        }
        if (!valid_track_id(args[0])) {
            return "ERR E_ARG";
        }
        Track *track = store_get(store, args[0]);
        if (track == NULL) {
            return "ERR E_NOENT";
        }
        long long low = 0;
        long long high = 0;
        if (!parse_ms(args[1], low) || !parse_ms(args[2], high)) {
            return "ERR E_ARG";
        }
        if (low > high) {
            return "ERR E_RANGE";
        }
        return format_range(args[0], scan_samples(*track, low, high));
    }
    if (cmd == "STATS") {
        if (args.size() != 1) {
            return "ERR E_ARG";
        }
        if (!valid_track_id(args[0])) {
            return "ERR E_ARG";
        }
        Track *track = store_get(store, args[0]);
        if (track == NULL) {
            return "ERR E_NOENT";
        }
        return format_stats(*track);
    }
    if (cmd == "RANK") {
        if (args.size() != 1) {
            return "ERR E_ARG";
        }
        int k = 0;
        if (!parse_k(args[0], k)) {
            return "ERR E_K";
        }
        return format_rank(store, k);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return "ERR E_ARG";
        }
        if (history_empty(history)) {
            return "ERR E_UNDO";
        }
        Record record = history_pop(history);
        string label = history_label(record);
        if (!history_apply(store, record)) {
            return "ERR E_UNDO";
        }
        return "OK UNDO " + label;
    }
    return "ERR E_CMD";
}

int run(istream &input) {
    Store store;
    History history;
    string line;
    while (getline(input, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string head = tokens[0];
        for (size_t i = 0; i < head.size(); i += 1) {
            head[i] = static_cast<char>(toupper(static_cast<unsigned char>(head[i])));
        }
        if (head == "QUIT") {
            break;
        }
        cout << dispatch(store, history, tokens) << "\n";
    }
    return 0;
}

int main(void) {
    return run(cin);
}
