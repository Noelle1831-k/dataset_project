#include "app.hpp"

using namespace std;

static bool lessQuery(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress;
    }
    return left->id < right->id;
}

void doQuery(Engine &engine, const vector<string> &args) {
    if (args.size() != 3) {
        engine.emit("ERR ARGS");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parseInt(args[1], lo) || !parseInt(args[2], hi)) {
        engine.emit("ERR BAD_INT");
        return;
    }
    if (!isStatusName(args[0])) {
        engine.emit("ERR STATUS");
        return;
    }
    vector<Task *> matches;
    for (size_t i = 0; i < engine.store.tasks.size(); i++) {
        Task &task = engine.store.tasks[i];
        if (taskStatus(task) == args[0] && task.progress >= lo && task.progress <= hi) {
            matches.push_back(&task);
        }
    }
    sort(matches.begin(), matches.end(), lessQuery);
    engine.emit("QUERY " + to_string(matches.size()));
    for (size_t i = 0; i < matches.size(); i++) {
        const Task &task = *matches[i];
        engine.emit("Q " + to_string(task.id) + " " + to_string(task.priority) + " " +
                    to_string(task.progress) + " " + task.title);
    }
}
