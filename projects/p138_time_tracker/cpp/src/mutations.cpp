#include "app.hpp"

using namespace std;

Result createTask(Store &store, const vector<string> &args) {
    if (args.size() != 3) {
        return errResult("ERR ARGS");
    }
    int tid = 0;
    string err;
    if (!parseId(args[0], tid, err)) {
        return errResult(err);
    }
    if (!validName(args[1])) {
        return errResult("ERR ARGS");
    }
    long long budget = 0;
    if (!parseRange(args[2], 0, MAX_BUDGET, budget, err)) {
        return errResult(err);
    }
    if (storeGet(store, tid) != NULL) {
        return errResult("ERR DUP");
    }
    Task task = { tid, args[1], budget, 0, -1, vector<long long>() };
    storeAdd(store, task);
    string line = "OK TASK " + to_string(tid) + " " + args[1] + " " + to_string(budget);
    return okResult(line);
}

Result deleteTask(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return errResult("ERR ARGS");
    }
    int tid = 0;
    string err;
    if (!parseId(args[0], tid, err)) {
        return errResult(err);
    }
    if (storeGet(store, tid) == NULL) {
        return errResult("ERR MISSING");
    }
    storeRemove(store, tid);
    return okResult("OK DEL " + to_string(tid));
}

Result startTimer(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return errResult("ERR ARGS");
    }
    int tid = 0;
    string err;
    if (!parseId(args[0], tid, err)) {
        return errResult(err);
    }
    long long stamp = 0;
    if (!parseRange(args[1], 0, MAX_BUDGET, stamp, err)) {
        return errResult(err);
    }
    Task *task = storeGet(store, tid);
    if (task == NULL) {
        return errResult("ERR MISSING");
    }
    if (task->since >= 0) {
        return errResult("ERR RUNNING");
    }
    task->since = stamp;
    return okResult("OK START " + to_string(tid));
}

Result stopTimer(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return errResult("ERR ARGS");
    }
    int tid = 0;
    string err;
    if (!parseId(args[0], tid, err)) {
        return errResult(err);
    }
    long long stamp = 0;
    if (!parseRange(args[1], 0, MAX_BUDGET, stamp, err)) {
        return errResult(err);
    }
    Task *task = storeGet(store, tid);
    if (task == NULL) {
        return errResult("ERR MISSING");
    }
    if (task->since < 0) {
        return errResult("ERR NOTRUNNING");
    }
    if (stamp < task->since) {
        return errResult("ERR TIME");
    }
    task->elapsed += stamp - task->since;
    task->since = -1;
    return okResult("OK STOP " + to_string(tid) + " " + to_string(task->elapsed));
}

Result addAlarm(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return errResult("ERR ARGS");
    }
    int tid = 0;
    string err;
    if (!parseId(args[0], tid, err)) {
        return errResult(err);
    }
    long long at = 0;
    if (!parseRange(args[1], 0, MAX_BUDGET, at, err)) {
        return errResult(err);
    }
    Task *task = storeGet(store, tid);
    if (task == NULL) {
        return errResult("ERR MISSING");
    }
    for (size_t index = 0; index < task->alarms.size(); index += 1) {
        if (task->alarms[index] == at) {
            return errResult("ERR DUP");
        }
    }
    if (task->alarms.size() >= static_cast<size_t>(MAX_ALARMS)) {
        return errResult("ERR LIMIT");
    }
    task->alarms.push_back(at);
    sort(task->alarms.begin(), task->alarms.end());
    return okResult("OK ALARM " + to_string(tid) + " " + to_string(at));
}
