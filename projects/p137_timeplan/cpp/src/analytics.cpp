#include "app.hpp"

#include <cstddef>

Stats buildStats(const Store &store, int now) {
    Stats result = {0, 0, 0, 0, 0, 0, 0, 0};
    int progressSum = 0;
    int prioritySum = 0;
    std::size_t index = 0;
    while (index < store.tasks.size()) {
        const Task &task = store.tasks[index];
        result.count += 1;
        progressSum += task.progress;
        prioritySum += task.priority;
        if (task.priority > result.max_priority) {
            result.max_priority = task.priority;
        }
        if (task.done) {
            result.done += 1;
        } else {
            result.open += 1;
            result.load += task.duration;
            if (task.deadline < now) {
                result.overdue += 1;
            }
        }
        index += 1;
    }
    if (result.count > 0) {
        result.avg_progress = progressSum / result.count;
        result.avg_priority = prioritySum / result.count;
    }
    return result;
}

std::vector<std::string> statsRows(const Store &store, int now) {
    Stats values = buildStats(store, now);
    std::vector<std::string> rows;
    rows.push_back("COUNT " + std::to_string(values.count));
    rows.push_back("OPEN " + std::to_string(values.open));
    rows.push_back("DONE " + std::to_string(values.done));
    rows.push_back("LOAD " + std::to_string(values.load));
    rows.push_back("AVGPROG " + std::to_string(values.avg_progress));
    rows.push_back("AVGPRI " + std::to_string(values.avg_priority));
    rows.push_back("MAXPRI " + std::to_string(values.max_priority));
    rows.push_back("OVERDUE " + std::to_string(values.overdue));
    return rows;
}
