#include "app.hpp"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

std::string format_task(const Task &task) {
    std::string dep = task.dep.empty() ? "-" : task.dep;
    std::string member = task.member.empty() ? "-" : task.member;
    return "TASK " + task.ident + " " + task.status + " " + task.skill + " " +
           std::to_string(task.duration) + " " + std::to_string(task.priority) + " " +
           dep + " " + member;
}

std::string format_member(const Member &member) {
    std::string task = member.task.empty() ? "-" : member.task;
    std::string state = member.busy ? "BUSY" : "IDLE";
    return "MEMBER " + member.ident + " " + member.skill + " " + std::to_string(member.rate) +
           " " + state + " " + task + " " + std::to_string(member.completed);
}

static std::string task_detail(Store &store, const std::string &ident, std::vector<std::string> &lines) {
    std::map<std::string, Task>::iterator it = store.tasks.find(ident);
    if (it == store.tasks.end()) {
        return "NOTFOUND";
    }
    lines.push_back(format_task(it->second));
    return "";
}

static std::string member_detail(Store &store, const std::string &ident, std::vector<std::string> &lines) {
    std::map<std::string, Member>::iterator it = store.members.find(ident);
    if (it == store.members.end()) {
        return "NOTFOUND";
    }
    lines.push_back(format_member(it->second));
    return "";
}

static std::string list_tasks(Store &store, std::vector<std::string> &lines) {
    lines.push_back("LIST " + std::to_string(store.task_order.size()));
    for (std::size_t index = 0; index < store.task_order.size(); index += 1) {
        lines.push_back(format_task(store.tasks[store.task_order[index]]));
    }
    return "";
}

static std::string ready_tasks(Store &store, std::vector<std::string> &lines) {
    std::string ids = "";
    std::size_t count = 0;
    for (std::size_t index = 0; index < store.task_order.size(); index += 1) {
        const Task &task = store.tasks[store.task_order[index]];
        if (task.status != "PENDING" || !task.member.empty() || !store.dep_done(task)) {
            continue;
        }
        if (count > 0) {
            ids += " ";
        }
        ids += task.ident;
        count += 1;
    }
    std::string head = "READY " + std::to_string(count);
    if (count > 0) {
        head += " " + ids;
    }
    lines.push_back(head);
    return "";
}

static std::string budget_view(Store &store, std::vector<std::string> &lines) {
    lines.push_back("BUDGET " + std::to_string(store.remaining()) + " " + std::to_string(store.spent));
    return "";
}

std::string query_dispatch(Store &store, const std::vector<std::string> &args, std::vector<std::string> &lines) {
    if (args.empty()) {
        return "SYNTAX";
    }
    const std::string &mode = args[0];
    if (mode == "TASK") {
        if (args.size() != 2) {
            return "SYNTAX";
        }
        return task_detail(store, args[1], lines);
    }
    if (mode == "MEMBER") {
        if (args.size() != 2) {
            return "SYNTAX";
        }
        return member_detail(store, args[1], lines);
    }
    if (mode == "LIST") {
        if (args.size() != 1) {
            return "SYNTAX";
        }
        return list_tasks(store, lines);
    }
    if (mode == "READY") {
        if (args.size() != 1) {
            return "SYNTAX";
        }
        return ready_tasks(store, lines);
    }
    if (mode == "BUDGET") {
        if (args.size() != 1) {
            return "SYNTAX";
        }
        return budget_view(store, lines);
    }
    return "SYNTAX";
}
