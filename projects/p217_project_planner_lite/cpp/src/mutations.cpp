#include "app.hpp"

using namespace std;

string cmd_init(Store &store, History &history, const vector<string> &tokens) {
    if (!valid_arity(tokens, 2)) {
        return "ERR SYNTAX";
    }
    long long today = 0;
    if (!parse_bounded(tokens[1], 0, DAY_LIMIT, today)) {
        return "ERR RANGE";
    }
    store.reset((int)today);
    history.clear();
    return "OK INIT " + to_string(today);
}

string cmd_add(Store &store, History &history, const vector<string> &tokens) {
    if (!valid_arity(tokens, 5)) {
        return "ERR SYNTAX";
    }
    long long tid = 0;
    long long deadline = 0;
    long long priority = 0;
    long long effort = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, tid)) {
        return "ERR RANGE";
    }
    if (!parse_bounded(tokens[2], 0, DAY_LIMIT, deadline)) {
        return "ERR RANGE";
    }
    if (!parse_bounded(tokens[3], 1, 5, priority)) {
        return "ERR RANGE";
    }
    if (!parse_bounded(tokens[4], 1, UNIT_LIMIT, effort)) {
        return "ERR RANGE";
    }
    if (store.get((int)tid) != NULL) {
        return "ERR DUP_ID";
    }
    if (store.count() >= MAX_TASKS) {
        return "ERR CAPACITY";
    }
    history.record(store);
    store.insert(Task((int)tid, (int)deadline, (int)priority, (int)effort));
    return "OK ADD " + to_string(tid);
}

string cmd_log(Store &store, History &history, const vector<string> &tokens) {
    if (!valid_arity(tokens, 3)) {
        return "ERR SYNTAX";
    }
    long long tid = 0;
    long long units = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, tid)) {
        return "ERR RANGE";
    }
    if (!parse_bounded(tokens[2], 1, UNIT_LIMIT, units)) {
        return "ERR RANGE";
    }
    Task *task = store.get((int)tid);
    if (task == NULL) {
        return "ERR NO_TASK";
    }
    if (task->done_day >= 0) {
        return "ERR ALREADY_DONE";
    }
    history.record(store);
    task->progress += (int)units;
    if (task->progress >= task->effort) {
        task->progress = task->effort;
        task->done_day = store.today;
    }
    return "OK LOG " + to_string(tid) + " " + to_string(task->progress) +
        " " + task->status(store.today);
}

string cmd_del(Store &store, History &history, const vector<string> &tokens) {
    if (!valid_arity(tokens, 2)) {
        return "ERR SYNTAX";
    }
    long long tid = 0;
    if (!parse_bounded(tokens[1], 1, 1000000, tid)) {
        return "ERR RANGE";
    }
    if (store.get((int)tid) == NULL) {
        return "ERR NO_TASK";
    }
    history.record(store);
    store.remove((int)tid);
    return "OK DEL " + to_string(tid);
}

string cmd_day(Store &store, History &history, const vector<string> &tokens) {
    if (!valid_arity(tokens, 2)) {
        return "ERR SYNTAX";
    }
    long long delta = 0;
    if (!parse_bounded(tokens[1], 1, UNIT_LIMIT, delta)) {
        return "ERR RANGE";
    }
    if ((long long)store.today + delta > DAY_LIMIT) {
        return "ERR RANGE";
    }
    history.record(store);
    store.today += (int)delta;
    return "OK DAY " + to_string(store.today);
}
