#include "app.hpp"

std::string format_list_line(const Task &task) {
    std::string line = "LIST " + task.id + " " + task.assignee + " " + task.status;
    line += " " + std::to_string(task.priority);
    line += " " + std::to_string(task.deadline);
    line += " " + std::to_string(progress_of(task));
    return line;
}

std::string cmd_list(Store &store, const std::vector<std::string> &args) {
    if (args.size() > 2) {
        return "ERR ARG";
    }
    std::string member = "";
    std::string status = "";
    bool filter_member = false;
    if (args.size() >= 1) {
        if (to_upper(args[0]) != "ALL") {
            member = args[0];
            filter_member = true;
            if (find_member(store, member) == NULL) {
                return "ERR NOTFOUND";
            }
        }
    }
    if (args.size() == 2) {
        status = parse_status(args[1]);
        if (status.empty()) {
            return "ERR ARG";
        }
    }
    std::vector<std::string> lines;
    int count = 0;
    for (std::map<std::string, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        Task &task = it->second;
        if (filter_member && task.assignee != member) {
            continue;
        }
        if (!status.empty() && task.status != status) {
            continue;
        }
        lines.push_back(format_list_line(task));
        count += 1;
    }
    lines.push_back("END " + std::to_string(count));
    std::string result;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            result += "\n";
        }
        result += lines[i];
    }
    return result;
}
