#include "app.hpp"

static bool windowLess(const Task &a, const Task &b) {
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.id < b.id;
}

static bool idLess(const Task &a, const Task &b) {
    return a.id < b.id;
}

bool overlapPair(const Task &a, const Task &b) {
    return a.start < endOf(b) && b.start < endOf(a);
}

std::vector<Task> listWindow(const TaskStore &store, int start, int end) {
    std::vector<Task> rows;
    std::vector<Task> all = store.allTasks();
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i].start < end && endOf(all[i]) > start) {
            rows.push_back(all[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), windowLess);
    return rows;
}

std::vector<std::pair<std::string, std::string> > conflictPairs(const TaskStore &store) {
    std::vector<Task> all = store.allTasks();
    std::sort(all.begin(), all.end(), idLess);
    std::vector<std::pair<std::string, std::string> > pairs;
    size_t i = 0;
    while (i < all.size()) {
        size_t j = i + 1;
        while (j < all.size()) {
            if (overlapPair(all[i], all[j])) {
                pairs.push_back(std::make_pair(all[i].id, all[j].id));
            }
            j += 1;
        }
        i += 1;
    }
    std::sort(pairs.begin(), pairs.end());
    return pairs;
}
