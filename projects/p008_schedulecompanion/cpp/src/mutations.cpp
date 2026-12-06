#include "app.hpp"

using namespace std;

static int allocWeight(const Task &task) {
    int weight = 100 - task.progress;
    return -(task.priority * 100 + weight);
}

static bool lessAlloc(const Task *left, const Task *right) {
    int lw = allocWeight(*left);
    int rw = allocWeight(*right);
    if (lw != rw) {
        return lw < rw;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration;
    }
    return left->id < right->id;
}

static bool overlaps(int start, int duration, const vector<pair<int, int>> &intervals) {
    int end = start + duration;
    for (size_t i = 0; i < intervals.size(); i++) {
        int left = intervals[i].first;
        int right = intervals[i].second;
        if (start < right && left < end) {
            return true;
        }
    }
    return false;
}

static int greedyAssign(vector<Task *> pending, vector<pair<int, int>> &intervals,
                        vector<Task *> &assigned) {
    sort(pending.begin(), pending.end(), lessAlloc);
    vector<Task *> queue = pending;
    int cursor = 0;
    int rounds = 0;
    int limit = (int)pending.size();
    while (!queue.empty() && rounds <= limit) {
        rounds += 1;
        vector<Task *> retry;
        for (size_t i = 0; i < queue.size(); i++) {
            Task *task = queue[i];
            int start = cursor;
            if (!overlaps(start, task->duration, intervals)) {
                task->slot = start > 0 ? start : 1;
                intervals.push_back(make_pair(task->slot, task->slot + task->duration));
                cursor = task->slot + task->duration;
                assigned.push_back(task);
                continue;
            }
            int next = -1;
            for (size_t j = 0; j < intervals.size(); j++) {
                if (intervals[j].second >= start) {
                    next = intervals[j].second;
                    break;
                }
            }
            cursor = next > cursor ? next : cursor + 1;
            retry.push_back(task);
        }
        queue = retry;
    }
    return cursor;
}

void doAdd(Engine &engine, const vector<string> &args) {
    if (args.size() != 4) {
        engine.emit("ERR ARGS");
        return;
    }
    int id = 0;
    if (!parseInt(args[0], id) || id <= 0) {
        engine.emit("ERR BAD_ID");
        return;
    }
    if (findTask(engine.store, id) != nullptr) {
        engine.emit("ERR DUP_ID");
        return;
    }
    int priority = 0;
    int duration = 0;
    if (!parseInt(args[2], priority) || !parseInt(args[3], duration)) {
        engine.emit("ERR BAD_INT");
        return;
    }
    if (!inRange(priority, 0, 10) || !inRange(duration, 1, 480)) {
        engine.emit("ERR RANGE");
        return;
    }
    historyPush(engine.history, engine.store, "ADD");
    Task task;
    task.id = id;
    task.title = args[1];
    task.priority = priority;
    task.duration = duration;
    task.slot = 0;
    task.progress = 0;
    addTask(engine.store, task);
    engine.emit("OK ADD " + to_string(id) + " " + to_string(priority) + " " + to_string(duration));
}

void doSet(Engine &engine, const vector<string> &args) {
    if (args.size() != 3) {
        engine.emit("ERR ARGS");
        return;
    }
    int id = 0;
    if (!parseInt(args[0], id) || id <= 0) {
        engine.emit("ERR BAD_ID");
        return;
    }
    const string &field = args[1];
    if (!isFieldName(field)) {
        engine.emit("ERR FIELD");
        return;
    }
    Task *task = findTask(engine.store, id);
    if (task == nullptr) {
        engine.emit("ERR NO_ID");
        return;
    }
    if (field == "title") {
        historyPush(engine.history, engine.store, "SET");
        task->title = args[2];
        engine.emit("OK SET " + to_string(id) + " title " + args[2]);
        return;
    }
    int value = 0;
    if (!parseInt(args[2], value)) {
        engine.emit("ERR BAD_INT");
        return;
    }
    int lo = 0;
    int hi = 10;
    if (field == "duration") {
        lo = 1;
        hi = 480;
    } else if (field == "slot") {
        hi = 1440;
    } else if (field == "progress") {
        hi = 100;
    }
    if (!inRange(value, lo, hi)) {
        engine.emit("ERR RANGE");
        return;
    }
    if (field == "slot" && value > 0) {
        value = freeSlot(engine.store, id, value, task->duration);
    }
    historyPush(engine.history, engine.store, "SET");
    if (field == "priority") {
        task->priority = value;
    } else if (field == "duration") {
        task->duration = value;
    } else if (field == "slot") {
        task->slot = value;
    } else {
        task->progress = value;
    }
    engine.emit("OK SET " + to_string(id) + " " + field + " " + to_string(value));
}

void doDel(Engine &engine, const vector<string> &args) {
    if (args.size() != 1) {
        engine.emit("ERR ARGS");
        return;
    }
    int id = 0;
    if (!parseInt(args[0], id) || id <= 0) {
        engine.emit("ERR BAD_ID");
        return;
    }
    if (findTask(engine.store, id) == nullptr) {
        engine.emit("ERR NO_ID");
        return;
    }
    historyPush(engine.history, engine.store, "DEL");
    removeTask(engine.store, id);
    engine.emit("OK DEL " + to_string(id));
}

void doAlloc(Engine &engine, const vector<string> &args) {
    if (!args.empty()) {
        engine.emit("ERR ARGS");
        return;
    }
    historyPush(engine.history, engine.store, "ALLOC");
    vector<pair<int, int>> intervals;
    vector<Task *> ordered = orderedTasks(engine.store);
    for (size_t i = 0; i < ordered.size(); i++) {
        if (ordered[i]->slot > 0) {
            intervals.push_back(make_pair(ordered[i]->slot, taskEnd(*ordered[i])));
        }
    }
    vector<Task *> pending;
    for (size_t i = 0; i < ordered.size(); i++) {
        if (ordered[i]->slot == 0) {
            pending.push_back(ordered[i]);
        }
    }
    vector<Task *> assigned;
    int lastEnd = greedyAssign(pending, intervals, assigned);
    sort(assigned.begin(), assigned.end(), [](const Task *left, const Task *right) {
        return left->id < right->id;
    });
    for (size_t i = 0; i < assigned.size(); i++) {
        const Task &task = *assigned[i];
        engine.emit("ALLOC " + to_string(task.id) + " " + to_string(task.slot) + " " +
                    to_string(taskEnd(task)));
    }
    engine.emit("ALLOC_DONE " + to_string(assigned.size()) + " " + to_string(lastEnd));
}

void doProgress(Engine &engine, const vector<string> &args) {
    if (args.size() != 2) {
        engine.emit("ERR ARGS");
        return;
    }
    int id = 0;
    int delta = 0;
    if (!parseInt(args[0], id) || !parseInt(args[1], delta)) {
        engine.emit("ERR BAD_INT");
        return;
    }
    if (id <= 0) {
        engine.emit("ERR BAD_ID");
        return;
    }
    Task *task = findTask(engine.store, id);
    if (task == nullptr) {
        engine.emit("ERR NO_ID");
        return;
    }
    historyPush(engine.history, engine.store, "PROGRESS");
    int value = task->progress + delta;
    if (value > 100) {
        value = 100;
    } else if (value < 0) {
        value = 0;
    }
    task->progress = value;
    engine.emit("PROGRESS " + to_string(id) + " " + to_string(value) + " " + taskStatus(*task));
}
