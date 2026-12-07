#include "app.hpp"

using namespace std;

static vector<string> report_dispatch(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return {"ERR SYNTAX"};
    }
    string mode = to_lower(tokens[1]);
    vector<string> rest(tokens.begin() + 2, tokens.end());
    if (mode == "all" && rest.empty()) {
        return report_all(store);
    }
    if (mode == "open" && rest.empty()) {
        return report_open(store);
    }
    if (mode == "done" && rest.empty()) {
        return report_done(store);
    }
    if (mode == "overdue" && rest.empty()) {
        return report_overdue(store);
    }
    if (mode == "stats" && rest.empty()) {
        return report_stats(store);
    }
    if (mode == "due") {
        return report_due(store, rest);
    }
    if (mode == "task") {
        return report_task(store, rest);
    }
    if (mode == "top") {
        return report_top(store, rest);
    }
    return {"ERR SYNTAX"};
}

vector<string> handle_command(Store &store, History &history,
        const vector<string> &tokens, bool &ready) {
    string command = to_upper(tokens[0]);
    if (command == "INIT") {
        ready = true;
        return {cmd_init(store, history, tokens)};
    }
    if (!ready) {
        return {"ERR NO_INIT"};
    }
    if (command == "ADD") {
        return {cmd_add(store, history, tokens)};
    }
    if (command == "LOG") {
        return {cmd_log(store, history, tokens)};
    }
    if (command == "DEL") {
        return {cmd_del(store, history, tokens)};
    }
    if (command == "DAY") {
        return {cmd_day(store, history, tokens)};
    }
    if (command == "UNDO") {
        return {cmd_undo(store, history, tokens)};
    }
    if (command == "REPORT") {
        return report_dispatch(store, tokens);
    }
    return {"ERR UNKNOWN"};
}

int main(void) {
    Store store;
    History history;
    bool ready = false;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (to_upper(tokens[0]) == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX" << '\n';
                continue;
            }
            break;
        }
        vector<string> result = handle_command(store, history, tokens, ready);
        for (size_t i = 0; i < result.size(); i += 1) {
            cout << result[i] << '\n';
        }
    }
    return 0;
}
