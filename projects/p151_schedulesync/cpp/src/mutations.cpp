#include "app.hpp"

#include <string>

using namespace std;

namespace {
string resultLine(const string &status, const string &action, long long ident) {
    return status + " " + action + " " + to_string(ident);
}
}

string addTask(Store &store, History &history, const AddValues &values) {
    if (store.has(values.ident)) {
        return "ERR DUP_ID";
    }
    Task task(values.ident, values.title, values.priority,
              values.start, values.duration, values.tag);
    store.insert(task);
    history.record("ADD", task.ident, nullptr);
    return resultLine("OK", "ADD", task.ident);
}

string updateTask(Store &store, History &history, const UpdateValues &values) {
    Task *old = store.get(values.ident);
    if (old == nullptr) {
        return "ERR NOT_FOUND";
    }
    Task saved = old->clone();
    Task fresh(values.ident, old->title, values.priority,
               values.start, values.duration, old->tag);
    store.replace(fresh);
    history.record("UPDATE", fresh.ident, &saved);
    return resultLine("OK", "UPDATE", fresh.ident);
}

string deleteTask(Store &store, History &history, long long ident) {
    Task *old = store.get(ident);
    if (old == nullptr) {
        return "ERR NOT_FOUND";
    }
    Task saved = old->clone();
    store.remove(ident);
    history.record("DEL", ident, &saved);
    return resultLine("OK", "DEL", ident);
}

string rollback(Store &store, History &history) {
    string action;
    long long ident = 0;
    if (!history.undo(store, action, ident)) {
        return "ERR EMPTY";
    }
    return resultLine("OK", "UNDO " + action, ident);
}
