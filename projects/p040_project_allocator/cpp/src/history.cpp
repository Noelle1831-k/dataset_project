#include "app.hpp"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

Entry::Entry() : kind(""), id(""), task(""), member(""), cost(0), day(0) {
}

void History::clear() {
    entries.clear();
}

void History::record_add_member(const std::string &ident) {
    Entry entry;
    entry.kind = "ADD_MEMBER";
    entry.id = ident;
    entries.push_back(entry);
}

void History::record_add_task(const std::string &ident) {
    Entry entry;
    entry.kind = "ADD_TASK";
    entry.id = ident;
    entries.push_back(entry);
}

void History::record_assign(const std::string &task_id, const std::string &member_id) {
    Entry entry;
    entry.kind = "ASSIGN";
    entry.task = task_id;
    entry.member = member_id;
    entries.push_back(entry);
}

void History::record_start(const std::string &task_id, const std::string &member_id, long long cost, long long day) {
    Entry entry;
    entry.kind = "START";
    entry.task = task_id;
    entry.member = member_id;
    entry.cost = cost;
    entry.day = day;
    entries.push_back(entry);
}

void History::record_complete(const std::string &task_id, const std::string &member_id) {
    Entry entry;
    entry.kind = "COMPLETE";
    entry.task = task_id;
    entry.member = member_id;
    entries.push_back(entry);
}

std::string History::undo(Store &store) {
    if (entries.empty()) {
        return "HISTORY";
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "ADD_MEMBER") {
        store.drop_member(entry.id);
    } else if (entry.kind == "ADD_TASK") {
        store.drop_task(entry.id);
    } else if (entry.kind == "ASSIGN") {
        std::map<std::string, Task>::iterator task_it = store.tasks.find(entry.task);
        std::map<std::string, Member>::iterator member_it = store.members.find(entry.member);
        if (task_it != store.tasks.end()) {
            task_it->second.member = "";
        }
        if (member_it != store.members.end()) {
            member_it->second.busy = false;
            member_it->second.task = "";
        }
    } else if (entry.kind == "START") {
        std::map<std::string, Task>::iterator task_it = store.tasks.find(entry.task);
        if (task_it != store.tasks.end()) {
            task_it->second.status = "PENDING";
            task_it->second.cost = 0;
        }
        store.spent -= entry.cost;
        store.day -= entry.day;
    } else if (entry.kind == "COMPLETE") {
        std::map<std::string, Task>::iterator task_it = store.tasks.find(entry.task);
        std::map<std::string, Member>::iterator member_it = store.members.find(entry.member);
        if (task_it != store.tasks.end()) {
            task_it->second.status = "ACTIVE";
        }
        if (member_it != store.members.end()) {
            member_it->second.busy = true;
            member_it->second.task = entry.task;
            member_it->second.completed -= 1;
        }
    }
    return "";
}
