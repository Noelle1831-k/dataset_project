#include "common.hpp"

namespace engine {

i64 dom_bonus(const std::string &status) {
    if (status == "DOING") {
        return 40;
    }
    if (status == "DONE") {
        return 120;
    }
    if (status == "BLOCKED") {
        return -60;
    }
    return 0;
}

bool dom_is_status(const std::string &status) {
    return status == "TODO" || status == "DOING" || status == "DONE" || status == "BLOCKED";
}

bool dom_can_move(const std::string &src, const std::string &dst) {
    if (src == "TODO") {
        return dst == "DOING" || dst == "BLOCKED";
    }
    if (src == "DOING") {
        return dst == "DONE" || dst == "BLOCKED" || dst == "TODO";
    }
    if (src == "BLOCKED") {
        return dst == "TODO" || dst == "DOING";
    }
    if (src == "DONE") {
        return dst == "TODO";
    }
    return false;
}

bool dom_is_late(const Task &task, i64 tick) {
    return task.due <= tick && task.status != "DONE";
}

i64 dom_score(const Task &task) {
    return task.prio * 100 + task.est * 3 + dom_bonus(task.status) - task.due / 10;
}

i64 dom_trunc_div(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    i64 quotient = std::llabs(total) / count;
    return total >= 0 ? quotient : -quotient;
}

Task dom_make_task(std::string id, std::string title, i64 prio, i64 est, i64 due) {
    Task task;
    task.id = std::move(id);
    task.title = std::move(title);
    task.prio = prio;
    task.est = est;
    task.due = due;
    task.status = "TODO";
    task.rev = 1;
    return task;
}

}  // namespace engine
