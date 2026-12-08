#include "common.hpp"

namespace engine {

bool srch_less(const Task &left, const Task &right) {
    i64 left_score = dom_score(left);
    i64 right_score = dom_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left.prio != right.prio) {
        return left.prio > right.prio;
    }
    if (left.due != right.due) {
        return left.due < right.due;
    }
    return left.id < right.id;
}

std::vector<Task> srch_filter(std::vector<Task> tasks, const std::string *status,
                              const i64 *prio_min, const i64 *due_max) {
    std::vector<Task> rows;
    for (Task &task : tasks) {
        if (status != nullptr && task.status != *status) {
            continue;
        }
        if (prio_min != nullptr && task.prio < *prio_min) {
            continue;
        }
        if (due_max != nullptr && task.due > *due_max) {
            continue;
        }
        rows.push_back(task);
    }
    std::sort(rows.begin(), rows.end(), srch_less);
    return rows;
}

std::vector<Task> srch_topk(std::vector<Task> tasks, i64 k) {
    std::sort(tasks.begin(), tasks.end(), srch_less);
    if (k < static_cast<i64>(tasks.size())) {
        tasks.resize(static_cast<std::size_t>(k));
    }
    return tasks;
}

}  // namespace engine
