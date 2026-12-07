#include "app.hpp"

namespace query {

std::string render_task(const Task &task) {
    return "TASK " + std::to_string(task.id) + " " + std::to_string(task.dur) + " " +
           std::to_string(task.prio) + " " + std::to_string(task.deadline) + " " +
           parser::format_deps(task.deps);
}

std::vector<std::string> all_tasks(const Store &store) {
    std::vector<std::string> rows;
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        rows.push_back(render_task(store.tasks[i]));
    }
    return rows;
}

std::vector<std::string> matching_tasks(const Store &store, int prio_min, int dl_max) {
    std::vector<std::string> rows;
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        const Task &task = store.tasks[i];
        if (task.prio < prio_min) {
            continue;
        }
        if (task.deadline > dl_max) {
            continue;
        }
        rows.push_back(render_task(task));
    }
    return rows;
}

std::vector<std::string> handle_list(const Store &store, const std::vector<std::string> &raw) {
    std::vector<std::string> rows;
    if (raw.size() != 0) {
        rows.push_back("ERR SYNTAX");
        return rows;
    }
    rows = all_tasks(store);
    rows.push_back("LIST count=" + std::to_string(rows.size()));
    return rows;
}

std::vector<std::string> handle_query(const Store &store, const std::vector<std::string> &raw) {
    std::vector<std::string> rows;
    if (raw.size() != 2) {
        rows.push_back("ERR SYNTAX");
        return rows;
    }
    int prio_min = 0;
    int dl_max = 0;
    if (!parser::parse_uint(raw[0], prio_min) || !parser::in_range(prio_min, 0, 100)) {
        rows.push_back("ERR ARG");
        return rows;
    }
    if (!parser::parse_uint(raw[1], dl_max) || !parser::in_range(dl_max, 0, MAX_DEADLINE)) {
        rows.push_back("ERR ARG");
        return rows;
    }
    rows = matching_tasks(store, prio_min, dl_max);
    rows.push_back("QUERY count=" + std::to_string(rows.size()));
    return rows;
}

}
