#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

static bool task_before(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration;
    }
    return left->ident < right->ident;
}

static bool member_before(const Member *left, const Member *right) {
    if (left->completed != right->completed) {
        return left->completed > right->completed;
    }
    if (left->rate != right->rate) {
        return left->rate < right->rate;
    }
    return left->ident < right->ident;
}

static std::string rank_tasks(Store &store, int limit, std::vector<std::string> &lines) {
    std::vector<Task *> picks;
    for (std::size_t index = 0; index < store.task_order.size(); index += 1) {
        std::map<std::string, Task>::iterator it = store.tasks.find(store.task_order[index]);
        if (it == store.tasks.end()) {
            continue;
        }
        if (it->second.status == "DONE") {
            continue;
        }
        picks.push_back(&it->second);
    }
    std::sort(picks.begin(), picks.end(), task_before);
    if (static_cast<std::size_t>(limit) < picks.size()) {
        picks.resize(static_cast<std::size_t>(limit));
    }
    lines.push_back("RANK TASKS " + std::to_string(picks.size()));
    for (std::size_t index = 0; index < picks.size(); index += 1) {
        const Task *task = picks[index];
        lines.push_back(task->ident + " " + std::to_string(task->priority) + " " + std::to_string(task->duration));
    }
    return "";
}

static std::string rank_members(Store &store, int limit, std::vector<std::string> &lines) {
    std::vector<Member *> picks;
    for (std::size_t index = 0; index < store.member_order.size(); index += 1) {
        std::map<std::string, Member>::iterator it = store.members.find(store.member_order[index]);
        if (it == store.members.end()) {
            continue;
        }
        picks.push_back(&it->second);
    }
    std::sort(picks.begin(), picks.end(), member_before);
    if (static_cast<std::size_t>(limit) < picks.size()) {
        picks.resize(static_cast<std::size_t>(limit));
    }
    lines.push_back("RANK MEMBERS " + std::to_string(picks.size()));
    for (std::size_t index = 0; index < picks.size(); index += 1) {
        const Member *member = picks[index];
        lines.push_back(member->ident + " " + std::to_string(member->completed) + " " + std::to_string(member->rate));
    }
    return "";
}

std::string rank_dispatch(Store &store, const std::string &kind, int limit, std::vector<std::string> &lines) {
    if (limit < 0) {
        return "ARG";
    }
    if (kind == "TASKS") {
        return rank_tasks(store, limit, lines);
    }
    if (kind == "MEMBERS") {
        return rank_members(store, limit, lines);
    }
    return "SYNTAX";
}
