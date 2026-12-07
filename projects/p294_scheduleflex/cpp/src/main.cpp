#include "app.hpp"

#include <iostream>

using namespace std;

static const long long MAX_MINUTE = 1000000;
static const long long MAX_CLOCK = 1440;

static string handle_add(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 5)) {
        return "SYNTAX";
    }
    const string tid = tokens[1];
    const string title = tokens[2];
    if (!is_valid_id(tid) || !is_valid_title(title)) {
        return "ARG";
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!parse_int(tokens[3], 1, 5, priority)) {
        return "ARG";
    }
    if (!parse_int(tokens[4], 1, MAX_CLOCK, duration)) {
        return "ARG";
    }
    if (!parse_int(tokens[5], 0, MAX_MINUTE, deadline)) {
        return "ARG";
    }
    string err = add_task(st, tid, title, priority, duration, deadline);
    if (!err.empty()) {
        return err;
    }
    cout << "OK ADD " << tid << "\n";
    return "";
}

static string handle_sched(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "SYNTAX";
    }
    const string tid = tokens[1];
    long long start = 0;
    if (!is_valid_id(tid) || !parse_int(tokens[2], 0, MAX_MINUTE, start)) {
        return "ARG";
    }
    string err = place_task(st, tid, start, "SCHED");
    if (!err.empty()) {
        return err;
    }
    Task *task = find_task(st, tid);
    cout << "OK SCHED " << tid << " " << start << " " << start + task->duration << "\n";
    long long overrun = overrun_minutes(*task);
    if (overrun > 0) {
        cout << "LATE " << tid << " " << overrun << "\n";
    }
    return "";
}

static string handle_auto(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 1)) {
        return "SYNTAX";
    }
    const string tid = tokens[1];
    if (!is_valid_id(tid)) {
        return "ARG";
    }
    Task *task = find_task(st, tid);
    if (task == nullptr) {
        return "NOENT";
    }
    if (task->start >= 0) {
        return "STATE";
    }
    long long slot = find_earliest_slot(st, *task);
    if (slot < 0) {
        return "FULL";
    }
    string err = place_task(st, tid, slot, "AUTO");
    if (!err.empty()) {
        return err;
    }
    cout << "OK AUTO " << tid << " " << slot << " " << slot + task->duration << "\n";
    return "";
}

static string handle_query(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "SYNTAX";
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(tokens[1], 0, MAX_MINUTE, low)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_MINUTE, high)) {
        return "ARG";
    }
    if (low > high) {
        return "ARG";
    }
    vector<Task> rows = range_query(st, low, high);
    cout << "Q " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Task &task = rows[i];
        cout << "Q " << task.tid << " " << task.start << " " << task.start + task.duration
             << " " << task.priority << "\n";
    }
    return "";
}

static string handle_rank(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 1)) {
        return "SYNTAX";
    }
    long long want = 0;
    if (!parse_int(tokens[1], 1, 1000, want)) {
        return "ARG";
    }
    vector<RankRow> rows = rank_pending(st, want);
    cout << "R " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        cout << "R " << rows[i].pos << " " << rows[i].task.tid << " " << rows[i].score << "\n";
    }
    return "";
}

static string handle_hours(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "SYNTAX";
    }
    long long open_min = 0;
    long long close_min = 0;
    if (!parse_int(tokens[1], 0, MAX_CLOCK, open_min)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_CLOCK, close_min)) {
        return "ARG";
    }
    string err = set_hours(st, open_min, close_min);
    if (!err.empty()) {
        return err;
    }
    cout << "OK HOURS " << open_min << " " << close_min << "\n";
    return "";
}

static string handle_break(Store &st, const vector<string> &tokens) {
    if (!arity(tokens, 2)) {
        return "SYNTAX";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(tokens[1], 0, MAX_CLOCK, start)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_CLOCK, end)) {
        return "ARG";
    }
    string err = add_break(st, start, end);
    if (!err.empty()) {
        return err;
    }
    cout << "OK BREAK " << start << " " << end << "\n";
    return "";
}

static string handle(Store &st, const vector<string> &tokens) {
    const string cmd = tokens[0];
    if (cmd == "ADD") {
        return handle_add(st, tokens);
    }
    if (cmd == "DEL") {
        if (!arity(tokens, 1)) {
            return "SYNTAX";
        }
        if (!is_valid_id(tokens[1])) {
            return "ARG";
        }
        string err = delete_task(st, tokens[1]);
        if (!err.empty()) {
            return err;
        }
        cout << "OK DEL " << tokens[1] << "\n";
        return "";
    }
    if (cmd == "SCHED") {
        return handle_sched(st, tokens);
    }
    if (cmd == "AUTO") {
        return handle_auto(st, tokens);
    }
    if (cmd == "QUERY") {
        return handle_query(st, tokens);
    }
    if (cmd == "RANK") {
        return handle_rank(st, tokens);
    }
    if (cmd == "HOURS") {
        return handle_hours(st, tokens);
    }
    if (cmd == "BREAK") {
        return handle_break(st, tokens);
    }
    if (cmd == "STATS") {
        if (!arity(tokens, 0)) {
            return "SYNTAX";
        }
        cout << stats_line(st) << "\n";
        return "";
    }
    if (cmd == "UNDO") {
        if (!arity(tokens, 0)) {
            return "SYNTAX";
        }
        string undone = undo(st);
        if (undone.empty()) {
            return "EMPTY";
        }
        cout << "OK UNDO " << undone << "\n";
        return "";
    }
    return "SYNTAX";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Store st;
    init_store(st);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        string err = handle(st, tokens);
        if (!err.empty()) {
            cout << "ERR " << err << "\n";
        }
    }
    return 0;
}
