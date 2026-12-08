#include "common.hpp"

namespace engine {

bool valid_atom(const std::string &text, std::size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        const bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

Task make_task(const std::string &id, const std::string &title, i64 priority,
               i64 duration, i64 start) {
    Task task;
    task.id = id;
    task.title = title;
    task.priority = priority;
    task.duration = duration;
    task.start = start;
    task.progress = 0;
    return task;
}

i64 task_end(const Task &task) {
    return task.start + task.duration;
}

std::string task_status(const Task &task) {
    if (task.progress == 0) {
        return "PENDING";
    }
    if (task.progress >= MAX_PROGRESS) {
        return "DONE";
    }
    return "ACTIVE";
}

i64 task_score(const Task &task) {
    return task.priority * 10000 + task.progress * 100 +
           (MAX_MINUTE - task_end(task));
}

bool overlaps(const Task &left, const Task &right) {
    return left.start < task_end(right) && right.start < task_end(left);
}

Status validate_task(const Task &task) {
    if (task.priority < MIN_PRIORITY || task.priority > MAX_PRIORITY) {
        return Status::BadRange;
    }
    if (task.duration < MIN_DURATION || task.duration > MAX_DURATION) {
        return Status::BadRange;
    }
    if (task.start < MIN_START || task.start > MAX_MINUTE) {
        return Status::BadRange;
    }
    if (task.progress < MIN_PROGRESS || task.progress > MAX_PROGRESS) {
        return Status::BadRange;
    }
    if (task_end(task) > MAX_MINUTE) {
        return Status::BadRange;
    }
    return Status::Ok;
}

}  // namespace engine
