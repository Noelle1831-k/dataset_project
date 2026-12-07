#include "app.hpp"

using namespace std;

string add_task(Store &db, History &hist, const vector<string> &args) {
    Task task;
    if (!parse_add(args, task)) {
        return "ERR ARG";
    }
    if (has_task(db, task.id)) {
        return "ERR DUP";
    }
    if (!insert_task(db, task)) {
        return "ERR FULL";
    }
    record(hist, "ADD", task.id, NULL);
    return "OK ADD " + to_string(task.id);
}

string update_task(Store &db, History &hist, const vector<string> &args) {
    int id = 0;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (!parse_update(args, id, priority, duration, deadline)) {
        return "ERR ARG";
    }
    Task *current = find_task(db, id);
    if (current == NULL) {
        return "ERR NOTFOUND";
    }
    Task old = *current;
    current->priority = priority;
    current->duration = duration;
    current->deadline = deadline;
    record(hist, "UPDATE", id, &old);
    return "OK UPDATE " + to_string(id);
}

string delete_task(Store &db, History &hist, const vector<string> &args) {
    int id = 0;
    if (!parse_id_arg(args, id)) {
        return "ERR ARG";
    }
    Task removed;
    if (!remove_task(db, id, removed)) {
        return "ERR NOTFOUND";
    }
    record(hist, "DEL", id, &removed);
    return "OK DEL " + to_string(id);
}

string complete_task(Store &db, History &hist, const vector<string> &args) {
    int id = 0;
    if (!parse_id_arg(args, id)) {
        return "ERR ARG";
    }
    Task *current = find_task(db, id);
    if (current == NULL) {
        return "ERR NOTFOUND";
    }
    if (current->done) {
        return "ERR STATE";
    }
    Task old = *current;
    current->done = true;
    record(hist, "DONE", id, &old);
    return "OK DONE " + to_string(id);
}
