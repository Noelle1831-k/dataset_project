#include "app.hpp"

bool rank_less(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    return left.id < right.id;
}

std::vector<Task> ordered_tasks(Store &store) {
    std::vector<Task> tasks;
    for (std::map<std::string, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        tasks.push_back(it->second);
    }
    std::sort(tasks.begin(), tasks.end(), rank_less);
    return tasks;
}

std::string format_rank_line(const Task &task) {
    std::string line = "RANK " + task.id;
    line += " " + std::to_string(task.priority);
    line += " " + std::to_string(task.deadline);
    line += " " + std::to_string(progress_of(task));
    return line;
}

std::string cmd_rank(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    int limit = 0;
    if (!parse_int(args[0], limit)) {
        return "ERR ARG";
    }
    if (!in_range(limit, 0, 100000)) {
        return "ERR RANGE";
    }
    std::vector<Task> tasks = ordered_tasks(store);
    std::vector<std::string> lines;
    std::size_t index = 0;
    while (index < tasks.size() && static_cast<int>(index) < limit) {
        lines.push_back(format_rank_line(tasks[index]));
        index += 1;
    }
    lines.push_back("END " + std::to_string(index));
    std::string result;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            result += "\n";
        }
        result += lines[i];
    }
    return result;
}
