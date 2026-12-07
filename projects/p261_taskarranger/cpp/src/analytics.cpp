#include "app.hpp"

namespace {

int category_index(const std::string &name) {
    const std::vector<std::string> &names = categories();
    for (std::size_t i = 0; i < names.size(); i += 1) {
        if (names[i] == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

}  // namespace

std::vector<std::string> render_stats(const Store &store) {
    int total = static_cast<int>(store.items.size());
    int scheduled = 0;
    int used = 0;
    int sum_priority = 0;
    std::vector<int> counts(categories().size(), 0);
    std::vector<int> minutes(categories().size(), 0);
    for (std::size_t i = 0; i < store.items.size(); i += 1) {
        const Task &task = store.items[i];
        sum_priority += task.priority;
        int slot = category_index(task.category);
        if (slot >= 0) {
            counts[static_cast<std::size_t>(slot)] += 1;
            minutes[static_cast<std::size_t>(slot)] += task.duration;
        }
        if (task.start >= 0) {
            scheduled += 1;
            used += task.duration;
        }
    }
    int mean = 0;
    if (total > 0) {
        mean = (sum_priority * 100) / total;
    }
    int utilisation = (used * 10000) / kDayMinutes;
    std::vector<std::string> lines;
    lines.push_back("STATS " + std::to_string(total));
    lines.push_back("SCHED " + std::to_string(scheduled));
    lines.push_back("USED " + std::to_string(used));
    lines.push_back("IDLE " + std::to_string(kDayMinutes - used));
    lines.push_back("PRIO " + std::to_string(sum_priority) + " " + std::to_string(mean));
    lines.push_back("UTIL " + std::to_string(utilisation));
    const std::vector<std::string> &names = categories();
    for (std::size_t i = 0; i < names.size(); i += 1) {
        if (counts[i] > 0) {
            lines.push_back("CAT " + names[i] + " " + std::to_string(counts[i]) +
                            " " + std::to_string(minutes[i]));
        }
    }
    return lines;
}
