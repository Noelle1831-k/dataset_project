#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::create(const vector<string> &args) {
    if (args.size() != 5) return {"ERR ARGS"};
    if (!lexIdentifier(args[0]) || !lexIdentifier(args[1])) return {"ERR NAME"};
    i64 priority = 0, points = 0, due = 0;
    string error;
    if (!lexBounded(args[2], 1, 5, priority, error)) return {"ERR " + error};
    if (!lexBounded(args[3], 0, 1000, points, error)) return {"ERR " + error};
    if (!lexBounded(args[4], 0, 365, due, error)) return {"ERR " + error};
    if (registry_.exists(args[0])) return {"ERR EXISTS"};
    Snapshot saved = registry_.snapshot();
    registry_.insert(domBuildTask(args[0], args[1], priority, points, due));
    journal_.record(saved);
    return {"OK CREATE " + args[0]};
}

vector<string> OperationEngine::update(const vector<string> &args) {
    if (args.size() < 2) return {"ERR ARGS"};
    if (!lexIdentifier(args[0])) return {"ERR NAME"};
    Task *task = registry_.fetch(args[0]);
    if (task == nullptr) return {"ERR NOTFOUND"};
    struct Change { string key; string text; i64 number; };
    vector<Change> changes;
    set<string> seen;
    for (size_t index = 1; index < args.size(); ++index) {
        string key, value;
        if (!lexAssignment(args[index], key, value)) return {"ERR ARGS"};
        if (!(key == "owner" || key == "priority" || key == "points" || key == "due" || key == "status")) {
            return {"ERR ARGS"};
        }
        if (seen.count(key)) return {"ERR ARGS"};
        seen.insert(key);
        Change change{key, value, 0};
        if (key == "owner") {
            if (!lexIdentifier(value)) return {"ERR NAME"};
        } else if (key == "status") {
            if (!domValidStatus(value)) return {"ERR STATUS"};
            if (!domValidTransition(task->status, value)) return {"ERR STATE"};
        } else {
            i64 low = key == "priority" ? 1 : 0;
            i64 high = key == "priority" ? 5 : (key == "points" ? 1000 : 365);
            string numberError;
            if (!lexBounded(value, low, high, change.number, numberError)) return {"ERR " + numberError};
        }
        changes.push_back(change);
    }
    Snapshot saved = registry_.snapshot();
    for (const Change &change : changes) {
        if (change.key == "owner") task->owner = change.text;
        else if (change.key == "status") task->status = change.text;
        else if (change.key == "priority") task->priority = change.number;
        else if (change.key == "points") task->points = change.number;
        else task->due = change.number;
    }
    journal_.record(saved);
    return {"OK UPDATE " + args[0]};
}

vector<string> OperationEngine::remove(const vector<string> &args) {
    if (args.size() != 1) return {"ERR ARGS"};
    if (!lexIdentifier(args[0])) return {"ERR NAME"};
    if (!registry_.exists(args[0])) return {"ERR NOTFOUND"};
    Snapshot saved = registry_.snapshot();
    registry_.remove(args[0]);
    journal_.record(saved);
    return {"OK REMOVE " + args[0]};
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) return {"ERR ARGS"};
    i64 count = 0;
    string error;
    if (!lexBounded(args[0], 1, 50, count, error)) return {"ERR " + error};
    if (journal_.empty()) return {"ERR EMPTY"};
    Snapshot target;
    int actual = 0;
    journal_.rewind(static_cast<int>(count), actual, target);
    registry_.restore(target);
    return {"OK ROLLBACK " + to_string(actual)};
}
