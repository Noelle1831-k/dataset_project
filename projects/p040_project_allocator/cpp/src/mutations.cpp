#include "app.hpp"

#include <map>
#include <string>

std::string add_member(Store &store, const std::string &ident, const std::string &skill, int rate) {
    if (store.members.find(ident) != store.members.end()) {
        return "DUP";
    }
    store.add_member(Member(ident, skill, rate));
    return "";
}

std::string add_task(Store &store, const std::string &ident, const std::string &skill, int duration, int priority, const std::string &dep) {
    if (store.tasks.find(ident) != store.tasks.end()) {
        return "DUP";
    }
    if (dep != "-" && store.tasks.find(dep) == store.tasks.end()) {
        return "NOTFOUND";
    }
    std::string real_dep = dep == "-" ? "" : dep;
    store.add_task(Task(ident, skill, duration, priority, real_dep));
    return "";
}

std::string assign(Store &store, const std::string &task_id, const std::string &member_id) {
    std::map<std::string, Task>::iterator task_it = store.tasks.find(task_id);
    std::map<std::string, Member>::iterator member_it = store.members.find(member_id);
    if (task_it == store.tasks.end() || member_it == store.members.end()) {
        return "NOTFOUND";
    }
    Task &task = task_it->second;
    Member &member = member_it->second;
    if (task.status != "PENDING") {
        return "STATE";
    }
    if (!task.member.empty()) {
        return "STATE";
    }
    if (member.busy) {
        return "BUSY";
    }
    if (member.skill != task.skill) {
        return "SKILL";
    }
    task.member = member_id;
    member.busy = true;
    member.task = task_id;
    return "";
}

std::string start(Store &store, const std::string &task_id) {
    std::map<std::string, Task>::iterator task_it = store.tasks.find(task_id);
    if (task_it == store.tasks.end()) {
        return "NOTFOUND";
    }
    Task &task = task_it->second;
    if (task.status != "PENDING" || task.member.empty()) {
        return "STATE";
    }
    std::map<std::string, Member>::iterator member_it = store.members.find(task.member);
    if (member_it == store.members.end()) {
        return "NOTFOUND";
    }
    if (!store.dep_done(task)) {
        return "DEP";
    }
    long long cost = static_cast<long long>(member_it->second.rate) * task.duration;
    if (cost > store.remaining()) {
        return "BUDGET";
    }
    task.status = "ACTIVE";
    task.cost = cost;
    store.spent += cost;
    store.day += task.duration;
    return "";
}

std::string complete(Store &store, const std::string &task_id) {
    std::map<std::string, Task>::iterator task_it = store.tasks.find(task_id);
    if (task_it == store.tasks.end()) {
        return "NOTFOUND";
    }
    Task &task = task_it->second;
    if (task.status != "ACTIVE") {
        return "STATE";
    }
    std::map<std::string, Member>::iterator member_it = store.members.find(task.member);
    if (member_it == store.members.end()) {
        return "NOTFOUND";
    }
    task.status = "DONE";
    member_it->second.busy = false;
    member_it->second.task = "";
    member_it->second.completed += 1;
    return "";
}
