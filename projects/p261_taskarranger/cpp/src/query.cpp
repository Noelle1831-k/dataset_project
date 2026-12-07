#include "app.hpp"

#include <algorithm>

namespace {

bool listing_less(const Task &a, const Task &b) {
    bool a_scheduled = a.start >= 0;
    bool b_scheduled = b.start >= 0;
    if (a_scheduled != b_scheduled) {
        return a_scheduled;
    }
    if (a_scheduled && a.start != b.start) {
        return a.start < b.start;
    }
    return a.task_id < b.task_id;
}

std::string parse_filter(const std::vector<std::string> &args, std::string &category,
                         int &min_priority, int &max_duration) {
    if (args.size() != 3) {
        return "ARGS";
    }
    category = args[0];
    if (category != "*" && !valid_category(category)) {
        return "CAT";
    }
    if (!parse_int(args[1], min_priority) || min_priority < 0 || min_priority > 5) {
        return "PRIO";
    }
    if (!parse_int(args[2], max_duration)) {
        return "DUR";
    }
    if (max_duration != 0 && !valid_duration(max_duration)) {
        return "DUR";
    }
    return "";
}

}  // namespace

std::vector<std::string> render_list(Store &store, const std::vector<std::string> &args) {
    std::string category;
    int min_priority = 0;
    int max_duration = 0;
    std::string error = parse_filter(args, category, min_priority, max_duration);
    if (!error.empty()) {
        return {"ERR " + error};
    }
    std::vector<Task> hits;
    for (std::size_t i = 0; i < store.items.size(); i += 1) {
        const Task &task = store.items[i];
        if (category != "*" && task.category != category) {
            continue;
        }
        if (task.priority < min_priority) {
            continue;
        }
        if (max_duration > 0 && task.duration > max_duration) {
            continue;
        }
        hits.push_back(task);
    }
    std::sort(hits.begin(), hits.end(), listing_less);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(hits.size()));
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(hits[i].render());
    }
    return lines;
}
