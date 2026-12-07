#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::handle_register(const FieldMap &fields) {
    const vector<string> wanted = {"id", "title", "priority", "est", "deadline"};
    if (unknown_keys(fields, wanted) || !require_keys(fields, wanted)) {
        return {ERR_ARG};
    }
    i64 priority = 0;
    i64 est = 0;
    i64 deadline = 0;
    if (!valid_name(fields.get("id"), MAX_ID_LEN) || !valid_name(fields.get("title"), MAX_TITLE_LEN) ||
        !decode_int(fields.get("priority"), 1, 5, priority) ||
        !decode_int(fields.get("est"), 1, 1440, est) ||
        !decode_int(fields.get("deadline"), 0, MAX_DAY, deadline)) {
        return {ERR_ARG};
    }
    Task task;
    task.id = fields.get("id");
    task.title = fields.get("title");
    task.priority = priority;
    task.est = est;
    task.deadline = deadline;
    if (registry_.get(task.id) != nullptr) {
        return {ERR_DUP};
    }
    journal_.capture(registry_.snapshot());
    registry_.add(task);
    return {"OK REGISTER id=" + task.id + " priority=" + to_string(task.priority) +
            " est=" + to_string(task.est) + " deadline=" + to_string(task.deadline)};
}

vector<string> OperationEngine::handle_update(const FieldMap &fields) {
    const vector<string> allowed = {"id", "title", "priority", "est", "deadline"};
    if (unknown_keys(fields, allowed) || !require_keys(fields, {"id"})) {
        return {ERR_ARG};
    }
    Task *task = registry_.get(fields.get("id"));
    if (task == nullptr) {
        return {ERR_NOT_FOUND};
    }
    vector<string> changed;
    for (size_t index = 1; index < allowed.size(); ++index) {
        if (fields.has(allowed[index])) {
            changed.push_back(allowed[index]);
        }
    }
    if (changed.size() != 1) {
        return {ERR_ARG};
    }
    const string &field = changed[0];
    i64 parsed = 0;
    string text;
    bool ok = true;
    if (field == "title") {
        ok = valid_name(fields.get("title"), MAX_TITLE_LEN);
        text = fields.get("title");
    } else if (field == "priority") {
        ok = decode_int(fields.get("priority"), 1, 5, parsed);
    } else if (field == "est") {
        ok = decode_int(fields.get("est"), 1, 1440, parsed);
    } else {
        ok = decode_int(fields.get("deadline"), 0, MAX_DAY, parsed);
        if (ok && task->length > 0 && task->start + task->length > (parsed + 1) * DAY_MINUTES) {
            ok = false;
        }
    }
    if (!ok) {
        return {ERR_ARG};
    }
    journal_.capture(registry_.snapshot());
    if (field == "title") {
        task->title = text;
    } else if (field == "priority") {
        task->priority = parsed;
    } else if (field == "est") {
        task->est = parsed;
    } else {
        task->deadline = parsed;
    }
    string value = (field == "title") ? text : to_string(parsed);
    return {"OK UPDATE id=" + task->id + " field=" + field + " value=" + value};
}

vector<string> OperationEngine::handle_plan(const FieldMap &fields) {
    const vector<string> wanted = {"id", "start", "len"};
    if (unknown_keys(fields, wanted) || !require_keys(fields, wanted)) {
        return {ERR_ARG};
    }
    Task *task = registry_.get(fields.get("id"));
    if (task == nullptr) {
        return {ERR_NOT_FOUND};
    }
    if (task_status(*task) == Status::Done) {
        return {ERR_ARG};
    }
    i64 start = 0;
    i64 length = 0;
    if (!decode_int(fields.get("start"), 0, MAX_MINUTES, start) ||
        !decode_int(fields.get("len"), 1, 1440, length) || length > remaining(*task)) {
        return {ERR_ARG};
    }
    i64 end = start + length;
    if (end > deadline_limit(*task) || end > MAX_MINUTES) {
        return {ERR_ARG};
    }
    if (registry_.find_conflict(task->id, start, end) != nullptr) {
        return {ERR_CONFLICT};
    }
    journal_.capture(registry_.snapshot());
    task->start = start;
    task->length = length;
    return {"OK PLAN id=" + task->id + " start=" + to_string(start) + " end=" + to_string(end) +
            " remaining=" + to_string(remaining(*task))};
}

vector<string> OperationEngine::handle_log(const FieldMap &fields) {
    const vector<string> wanted = {"id", "minutes"};
    if (unknown_keys(fields, wanted) || !require_keys(fields, wanted)) {
        return {ERR_ARG};
    }
    Task *task = registry_.get(fields.get("id"));
    if (task == nullptr) {
        return {ERR_NOT_FOUND};
    }
    i64 minutes = 0;
    if (!decode_int(fields.get("minutes"), 1, 1440, minutes) ||
        task_status(*task) == Status::Done || minutes > remaining(*task)) {
        return {ERR_ARG};
    }
    journal_.capture(registry_.snapshot());
    task->spent += minutes;
    return {"OK LOG id=" + task->id + " spent=" + to_string(task->spent) +
            " remaining=" + to_string(remaining(*task)) + " status=" + status_name(task_status(*task))};
}

vector<string> OperationEngine::handle_remove(const FieldMap &fields) {
    if (unknown_keys(fields, {"id"}) || !require_keys(fields, {"id"})) {
        return {ERR_ARG};
    }
    Task *task = registry_.get(fields.get("id"));
    if (task == nullptr) {
        return {ERR_NOT_FOUND};
    }
    string id = task->id;
    journal_.capture(registry_.snapshot());
    registry_.remove(id);
    return {"OK REMOVE id=" + id};
}

vector<string> OperationEngine::handle_filter(const FieldMap &fields) {
    Query query;
    if (!decode_filter(fields, query)) {
        return {ERR_ARG};
    }
    vector<Task> rows = select(registry_.all(), query);
    vector<string> lines = {"COUNT " + to_string(rows.size())};
    for (const Task &task : rows) {
        lines.push_back(render_task(task));
    }
    return lines;
}

vector<string> OperationEngine::handle_rollback(const FieldMap &fields) {
    if (unknown_keys(fields, {"n"}) || !require_keys(fields, {"n"})) {
        return {ERR_ARG};
    }
    i64 steps = 0;
    if (!decode_int(fields.get("n"), 1, 100000, steps)) {
        return {ERR_ARG};
    }
    i64 restored = 0;
    if (!journal_.rollback(steps, registry_, restored)) {
        return {ERR_RANGE};
    }
    return {"OK ROLLBACK n=" + to_string(steps) + " tasks=" + to_string(restored)};
}
