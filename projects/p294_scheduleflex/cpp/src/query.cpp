#include "app.hpp"

static bool compare_start(const Task &a, const Task &b) {
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.tid < b.tid;
}

std::vector<Task> by_start(const Store &st) {
    std::vector<Task> rows;
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        if (it->second.start < 0) {
            continue;
        }
        rows.push_back(it->second);
    }
    std::sort(rows.begin(), rows.end(), compare_start);
    return rows;
}

std::vector<Task> range_query(const Store &st, long long low, long long high) {
    std::vector<Task> rows = by_start(st);
    std::vector<Task> out;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].start >= low && rows[i].start < high) {
            out.push_back(rows[i]);
        }
    }
    return out;
}
