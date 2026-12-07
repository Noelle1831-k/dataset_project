#include "app.hpp"

using namespace std;

bool validateSlot(int prio, int dur, int start, int deadline) {
    if (prio < 1 || prio > 5) {
        return false;
    }
    if (dur < 1 || dur > 480) {
        return false;
    }
    if (start < 0 || start > 100000) {
        return false;
    }
    if (deadline <= start || deadline > 200000) {
        return false;
    }
    return true;
}

string handleAdd(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 6) {
        return "ERR ARG";
    }
    const string &id = args[0];
    if (!isValidId(id)) {
        return "ERR SYNTAX";
    }
    int prio = 0;
    int dur = 0;
    int start = 0;
    int deadline = 0;
    if (!parseInteger(args[1], prio) || !parseInteger(args[2], dur)) {
        return "ERR SYNTAX";
    }
    if (!parseInteger(args[3], start) || !parseInteger(args[4], deadline)) {
        return "ERR SYNTAX";
    }
    if (!isValidTag(args[5])) {
        return "ERR SYNTAX";
    }
    if (!validateSlot(prio, dur, start, deadline)) {
        return "ERR RANGE";
    }
    if (findTask(store, id) != NULL) {
        return "ERR DUP";
    }
    Task task;
    task.id = id;
    task.prio = prio;
    task.dur = dur;
    task.start = start;
    task.deadline = deadline;
    task.progress = 0;
    task.tag = args[5];
    if (!insertTask(store, task)) {
        return "ERR CAP";
    }
    pushRecord(journal, id, false, NULL);
    return "OK ADD " + id;
}

static bool parseFieldValue(const string &field, const string &token, int &value, string &tagText) {
    if (field == "tag") {
        if (!isValidTag(token)) {
            return false;
        }
        tagText = token;
        return true;
    }
    if (field == "prio") {
        return parseIntIn(token, 1, 5, value);
    }
    if (field == "dur") {
        return parseIntIn(token, 1, 480, value);
    }
    if (field == "start") {
        return parseIntIn(token, 0, 100000, value);
    }
    return parseIntIn(token, 1, 200000, value);
}

string handleUpdate(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    const string &id = args[0];
    if (!isValidId(id)) {
        return "ERR SYNTAX";
    }
    Task *task = findTask(store, id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    const string &field = args[1];
    if (field != "prio" && field != "dur" && field != "start" && field != "deadline" && field != "tag") {
        return "ERR FIELD";
    }
    int value = 0;
    string tagText;
    if (!parseFieldValue(field, args[2], value, tagText)) {
        if (field == "tag") {
            return "ERR SYNTAX";
        }
        return "ERR RANGE";
    }
    Task updated = *task;
    int start = updated.start;
    int deadline = updated.deadline;
    if (field == "start") {
        start = value;
    }
    if (field == "deadline") {
        deadline = value;
    }
    if (deadline <= start) {
        return "ERR RANGE";
    }
    pushRecord(journal, id, true, task);
    if (field == "tag") {
        updated.tag = tagText;
    } else {
        if (field == "prio") {
            updated.prio = value;
        } else if (field == "dur") {
            updated.dur = value;
        } else if (field == "start") {
            updated.start = value;
        } else {
            updated.deadline = value;
        }
    }
    replaceTask(store, id, updated);
    return "OK UPD " + id;
}

string handleProgress(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    const string &id = args[0];
    if (!isValidId(id)) {
        return "ERR SYNTAX";
    }
    Task *task = findTask(store, id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    int delta = 0;
    if (!parseIntIn(args[1], -100, 100, delta)) {
        return "ERR SYNTAX";
    }
    pushRecord(journal, id, true, task);
    Task updated = *task;
    int total = updated.progress + delta;
    if (total < 0) {
        total = 0;
    }
    if (total > 100) {
        total = 100;
    }
    updated.progress = total;
    replaceTask(store, id, updated);
    return "OK PROG " + id + " " + to_string(total);
}

string handleDelete(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    const string &id = args[0];
    if (!isValidId(id)) {
        return "ERR SYNTAX";
    }
    Task *task = findTask(store, id);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    Task snapshot = *task;
    pushRecord(journal, id, true, &snapshot);
    removeTask(store, id);
    return "OK DEL " + id;
}
