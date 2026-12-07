#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> error_line(const string &code) {
    vector<string> lines;
    lines.push_back(code);
    return lines;
}

static vector<string> handle_sim(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return error_line("ERR SYNTAX");
    }
    string left_id = args[0];
    string right_id = args[1];
    if (!is_valid_id(left_id) || !is_valid_id(right_id)) {
        return error_line("ERR ARG");
    }
    string metric = parse_metric(args[2]);
    if (metric.empty()) {
        return error_line("ERR ARG");
    }
    Dataset *left = store.get(left_id);
    Dataset *right = store.get(right_id);
    if (left == nullptr || right == nullptr) {
        return error_line("ERR NOENT");
    }
    int score = sim_score(*left, *right, metric);
    vector<string> lines;
    lines.push_back("SIM " + metric + " " + left_id + " " + right_id + " " + to_string(score));
    return lines;
}

static vector<string> handle(Store &store, History &history, const vector<string> &words) {
    string verb = words[0];
    vector<string> args;
    for (size_t index = 1; index < words.size(); index += 1) {
        args.push_back(words[index]);
    }
    if (verb == "ADD") {
        return do_add(store, history, args);
    } else if (verb == "DEL") {
        return do_del(store, history, args);
    } else if (verb == "GET") {
        return do_get(store, args);
    } else if (verb == "LIST") {
        return do_list(store, args);
    } else if (verb == "MERGE") {
        return do_merge(store, history, args);
    } else if (verb == "SIM") {
        return handle_sim(store, args);
    } else if (verb == "NEAR") {
        return do_near(store, args);
    } else if (verb == "UNDO") {
        if (args.size() != 0) {
            return error_line("ERR SYNTAX");
        }
        return history.undo(store);
    } else if (verb == "STATS") {
        if (args.size() != 0) {
            return error_line("ERR SYNTAX");
        }
        return build_stats(store);
    }
    return error_line("ERR UNKNOWN");
}

int main() {
    Store store;
    History history;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> words = split_line(line);
        if (words.empty()) {
            continue;
        }
        if (words[0] == "QUIT") {
            break;
        }
        vector<string> produced = handle(store, history, words);
        for (const string &text : produced) {
            output.push_back(text);
        }
    }
    for (const string &text : output) {
        cout << text << "\n";
    }
    return 0;
}
