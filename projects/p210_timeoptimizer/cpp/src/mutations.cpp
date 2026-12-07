#include "app.hpp"

namespace mutations {

bool check_fields(const std::vector<std::string> &raw, int self_id, Task &out) {
    if (raw.size() != 5) {
        return false;
    }
    int dur = 0;
    int prio = 0;
    int deadline = 0;
    if (!parser::parse_uint(raw[1], dur) || !parser::parse_uint(raw[2], prio) ||
        !parser::parse_uint(raw[3], deadline)) {
        return false;
    }
    if (!parser::in_range(dur, 1, MAX_DUR)) {
        return false;
    }
    if (!parser::in_range(prio, 1, 100)) {
        return false;
    }
    if (!parser::in_range(deadline, 0, MAX_DEADLINE)) {
        return false;
    }
    std::vector<int> deps;
    if (!parser::parse_deps(raw[4], self_id, deps)) {
        return false;
    }
    out.id = self_id;
    out.dur = dur;
    out.prio = prio;
    out.deadline = deadline;
    out.deps = deps;
    return true;
}

std::string dep_error(const Store &store, const std::vector<int> &deps) {
    for (std::size_t i = 0; i < deps.size(); i += 1) {
        if (!store.has(deps[i])) {
            return "ERR DEP";
        }
    }
    return "";
}

std::string add_task(Store &store, History &history, const std::vector<std::string> &raw) {
    if (raw.size() != 5) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parser::parse_uint(raw[0], id) || !parser::in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    Task task;
    if (!check_fields(raw, id, task)) {
        return "ERR ARG";
    }
    std::string bad = dep_error(store, task.deps);
    if (!bad.empty()) {
        return bad;
    }
    if (store.has(id)) {
        return "ERR DUP";
    }
    if (store.count() >= static_cast<std::size_t>(CAP_TASKS)) {
        return "ERR CAP";
    }
    history.record(store);
    store.insert(task);
    return "OK ADD " + std::to_string(id);
}

std::string update_task(Store &store, History &history, const std::vector<std::string> &raw) {
    if (raw.size() != 5) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parser::parse_uint(raw[0], id) || !parser::in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    if (!store.has(id)) {
        return "ERR NOTFOUND";
    }
    Task task;
    if (!check_fields(raw, id, task)) {
        return "ERR ARG";
    }
    std::string bad = dep_error(store, task.deps);
    if (!bad.empty()) {
        return bad;
    }
    history.record(store);
    store.replace(task);
    return "OK UPD " + std::to_string(id);
}

std::string delete_task(Store &store, History &history, const std::vector<std::string> &raw) {
    if (raw.size() != 1) {
        return "ERR SYNTAX";
    }
    int id = 0;
    if (!parser::parse_uint(raw[0], id) || !parser::in_range(id, 1, MAX_ID)) {
        return "ERR ARG";
    }
    if (!store.has(id)) {
        return "ERR NOTFOUND";
    }
    history.record(store);
    store.remove(id);
    return "OK DEL " + std::to_string(id);
}

}
