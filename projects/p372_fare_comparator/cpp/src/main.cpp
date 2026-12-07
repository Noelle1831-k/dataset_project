#include "app.hpp"

using namespace std;

static void print_error(const string &code) {
    cout << "ERR " << code << "\n";
}

static void handle_compare(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        print_error("ARGS");
        return;
    }
    CompareArgs args = split_compare(tokens);
    if (!args.error.empty()) {
        print_error(args.error);
        return;
    }
    vector<RankedRow> rows;
    string error = compare_fares(store, args, rows);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    cout << "COUNT " << rows.size() << "\n";
    vector<long long> ranks = ranks_with_ties(rows);
    for (size_t i = 0; i < rows.size(); ++i) {
        cout << "RANK " << ranks[i] << " " << rows[i].id << " " << rows[i].mode << " "
             << rows[i].total << "\n";
    }
    RankedRow *best = best_row(rows);
    if (best != nullptr) {
        cout << "BEST " << best->id << " " << best->total << "\n";
    }
}

static void handle_stats(Store &store, const vector<string> &tokens) {
    string mode;
    string error = parse_stats_mode(tokens, mode);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    Stats stats = summarize(store, mode);
    for (const string &line : format_stats(stats)) {
        cout << line << "\n";
    }
}

static void handle_undo(Store &store, History &history, const vector<string> &tokens) {
    long long steps = 0;
    string error = parse_undo(tokens, steps);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    error = history.undo(store, steps);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    cout << "OK UNDO " << steps << "\n";
}

static void dispatch(Store &store, History &history, const vector<string> &tokens) {
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (command == "ADD") {
        string error = add_plan(store, history, tokens);
        if (error.empty()) {
            cout << "OK ADD " << tokens[1] << "\n";
        } else {
            print_error(error);
        }
    } else if (command == "UPDATE") {
        string error = update_plan(store, history, tokens);
        if (error.empty()) {
            cout << "OK UPDATE " << tokens[1] << "\n";
        } else {
            print_error(error);
        }
    } else if (command == "DEL") {
        string error = delete_plan(store, history, tokens);
        if (error.empty()) {
            cout << "OK DEL " << tokens[1] << "\n";
        } else {
            print_error(error);
        }
    } else if (command == "TRIP") {
        string error = add_trip_command(store, history, tokens);
        if (error.empty()) {
            cout << "OK TRIP " << tokens[1] << "\n";
        } else {
            print_error(error);
        }
    } else if (command == "COMPARE") {
        handle_compare(store, tokens);
    } else if (command == "STATS") {
        handle_stats(store, tokens);
    } else if (command == "UNDO") {
        handle_undo(store, history, tokens);
    } else {
        print_error("UNKNOWN_CMD");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string first = tokens[0];
        for (char &ch : first) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (first == "QUIT") {
            break;
        }
        dispatch(store, history, tokens);
    }
    return 0;
}
