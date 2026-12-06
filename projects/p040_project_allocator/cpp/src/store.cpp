#include "app.hpp"

#include <map>
#include <string>
#include <vector>

Member::Member() : ident(""), skill(""), rate(0), busy(false), task(""), completed(0) {
}

Member::Member(const std::string &id, const std::string &sk, int rt)
    : ident(id), skill(sk), rate(rt), busy(false), task(""), completed(0) {
}

Task::Task()
    : ident(""), skill(""), duration(0), priority(0), dep(""), status("PENDING"), member(""), cost(0) {
}

Task::Task(const std::string &id, const std::string &sk, int dur, int prio, const std::string &dp)
    : ident(id), skill(sk), duration(dur), priority(prio), dep(dp), status("PENDING"), member(""), cost(0) {
}

Counts::Counts() : total(0), done(0), active(0), pending(0), blocked(0) {
}

Store::Store() {
    reset(0);
}

void Store::reset(long long budget_value) {
    budget = budget_value;
    spent = 0;
    day = 0;
    members.clear();
    member_order.clear();
    tasks.clear();
    task_order.clear();
}

long long Store::remaining() const {
    return budget - spent;
}

void Store::add_member(const Member &member) {
    members[member.ident] = member;
    member_order.push_back(member.ident);
}

void Store::add_task(const Task &task) {
    tasks[task.ident] = task;
    task_order.push_back(task.ident);
}

void Store::drop_member(const std::string &ident) {
    members.erase(ident);
    for (std::size_t index = 0; index < member_order.size(); index += 1) {
        if (member_order[index] == ident) {
            member_order.erase(member_order.begin() + static_cast<long>(index));
            break;
        }
    }
}

void Store::drop_task(const std::string &ident) {
    tasks.erase(ident);
    for (std::size_t index = 0; index < task_order.size(); index += 1) {
        if (task_order[index] == ident) {
            task_order.erase(task_order.begin() + static_cast<long>(index));
            break;
        }
    }
}

bool Store::dep_done(const Task &task) const {
    if (task.dep.empty()) {
        return true;
    }
    std::map<std::string, Task>::const_iterator it = tasks.find(task.dep);
    return it != tasks.end() && it->second.status == "DONE";
}

Counts Store::counts() const {
    Counts result;
    result.total = static_cast<int>(task_order.size());
    for (std::size_t index = 0; index < task_order.size(); index += 1) {
        std::map<std::string, Task>::const_iterator it = tasks.find(task_order[index]);
        if (it == tasks.end()) {
            continue;
        }
        const Task &task = it->second;
        if (task.status == "DONE") {
            result.done += 1;
        } else if (task.status == "ACTIVE") {
            result.active += 1;
        } else {
            result.pending += 1;
            if (!dep_done(task)) {
                result.blocked += 1;
            }
        }
    }
    return result;
}
