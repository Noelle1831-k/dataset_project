#include "app.hpp"
#include <iostream>

using namespace std;

static vector<string> error_line(const string &code) {
    return vector<string>(1, "ERR " + code);
}

static vector<string> execute(const vector<string> &tokens, Store &store, History &history) {
    const string &cmd = tokens[0];
    if (cmd == "ADD") {
        if (tokens.size() != 6) {
            return error_line("SYNTAX");
        }
        int tid = 0;
        int priority = 0;
        int duration = 0;
        int deadline = 0;
        if (!parser::parse_int(tokens[1], 1, 1000000, tid)) {
            return error_line("ID");
        }
        bool p_ok = parser::parse_int(tokens[3], 1, 5, priority);
        bool d_ok = parser::parse_int(tokens[4], 1, 600, duration);
        bool t_ok = parser::parse_int(tokens[5], 1, 100000, deadline);
        if (!parser::is_name(tokens[2]) || !p_ok || !d_ok || !t_ok) {
            return error_line("ARG");
        }
        vector<Task> snapshot = store.snapshot();
        string code = mutations::add_task(store, tid, tokens[2], priority, duration, deadline);
        if (!code.empty()) {
            return error_line(code);
        }
        history.record(snapshot);
        return vector<string>(1, "OK ADD " + to_string(tid));
    }
    if (cmd == "UPDATE") {
        if (tokens.size() != 5) {
            return error_line("SYNTAX");
        }
        int tid = 0;
        int priority = 0;
        int duration = 0;
        int deadline = 0;
        if (!parser::parse_int(tokens[1], 1, 1000000, tid)) {
            return error_line("ID");
        }
        bool p_ok = parser::parse_int(tokens[2], 1, 5, priority);
        bool d_ok = parser::parse_int(tokens[3], 1, 600, duration);
        bool t_ok = parser::parse_int(tokens[4], 1, 100000, deadline);
        if (!p_ok || !d_ok || !t_ok) {
            return error_line("ARG");
        }
        vector<Task> snapshot = store.snapshot();
        string code = mutations::update_task(store, tid, priority, duration, deadline);
        if (!code.empty()) {
            return error_line(code);
        }
        history.record(snapshot);
        return vector<string>(1, "OK UPDATE " + to_string(tid));
    }
    if (cmd == "DONE") {
        if (tokens.size() != 3) {
            return error_line("SYNTAX");
        }
        int tid = 0;
        int actual = 0;
        if (!parser::parse_int(tokens[1], 1, 1000000, tid)) {
            return error_line("ID");
        }
        if (!parser::parse_int(tokens[2], 0, 1440, actual)) {
            return error_line("ARG");
        }
        vector<Task> snapshot = store.snapshot();
        string code = mutations::done_task(store, tid, actual);
        if (!code.empty()) {
            return error_line(code);
        }
        history.record(snapshot);
        return vector<string>(1, "OK DONE " + to_string(tid) + " " + to_string(actual));
    }
    if (cmd == "DEL") {
        if (tokens.size() != 2) {
            return error_line("SYNTAX");
        }
        int tid = 0;
        if (!parser::parse_int(tokens[1], 1, 1000000, tid)) {
            return error_line("ID");
        }
        vector<Task> snapshot = store.snapshot();
        string code = mutations::delete_task(store, tid);
        if (!code.empty()) {
            return error_line(code);
        }
        history.record(snapshot);
        return vector<string>(1, "OK DEL " + to_string(tid));
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return error_line("SYNTAX");
        }
        vector<Task> frame;
        if (!history.undo(frame)) {
            return error_line("EMPTY");
        }
        store.restore(frame);
        return vector<string>(1, "OK UNDO");
    }
    if (cmd == "LIST") {
        if (tokens.size() != 3) {
            return error_line("SYNTAX");
        }
        int limit = 0;
        if (!parser::is_mode(tokens[1]) || !parser::parse_int(tokens[2], 1, 100, limit)) {
            return error_line("ARG");
        }
        vector<Task> selected = query::list_tasks(store, tokens[1], limit);
        vector<string> lines;
        for (size_t i = 0; i < selected.size(); i += 1) {
            const Task &task = selected[i];
            lines.push_back("TASK " + to_string(task.tid) + " " + task.name + " " +
                            to_string(task.priority) + " " + to_string(task.duration) + " " +
                            to_string(task.deadline) + " " + parser::status_token(task.status) +
                            " " + to_string(task.start) + " " + to_string(task.finish));
        }
        lines.push_back("COUNT " + to_string(selected.size()));
        return lines;
    }
    if (cmd == "SCHED") {
        if (tokens.size() != 2) {
            return error_line("SYNTAX");
        }
        int start = 0;
        if (!parser::parse_int(tokens[1], 0, 100000, start)) {
            return error_line("ARG");
        }
        vector<Task> snapshot = store.snapshot();
        ScheduleResult result;
        mutations::schedule_tasks(store, start, result);
        if (!result.slots.empty()) {
            history.record(snapshot);
        }
        vector<string> lines;
        for (size_t i = 0; i < result.slots.size(); i += 1) {
            const Task &task = result.slots[i];
            lines.push_back("SLOT " + to_string(task.tid) + " " + to_string(task.start) +
                            " " + to_string(task.finish));
        }
        lines.push_back("SCHEDULED " + to_string(result.slots.size()) + " MISSED " +
                        to_string(result.missed) + " END " + to_string(result.cursor));
        return lines;
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            return error_line("SYNTAX");
        }
        return analytics::stats_lines(store.tasks);
    }
    return error_line("SYNTAX");
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines = execute(tokens, store, history);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << '\n';
        }
    }
    return 0;
}
