#include "app.hpp"

int taskScore(const Task &task) {
    return task.priority * 1000 + (1440 - task.start);
}

static bool rankLess(const Task &a, const Task &b) {
    int sa = taskScore(a);
    int sb = taskScore(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.id < b.id;
}

std::vector<Task> rankTopk(const TaskStore &store, int k) {
    std::vector<Task> rows = store.allTasks();
    std::sort(rows.begin(), rows.end(), rankLess);
    if (k < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

static bool planLess(const Task &a, const Task &b) {
    int ea = endOf(a);
    int eb = endOf(b);
    if (ea != eb) {
        return ea < eb;
    }
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.id < b.id;
}

PlanResult planWindow(const TaskStore &store, int start, int end) {
    std::vector<Task> picks;
    std::vector<Task> all = store.allTasks();
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i].start >= start && endOf(all[i]) <= end) {
            picks.push_back(all[i]);
        }
    }
    std::sort(picks.begin(), picks.end(), planLess);
    int n = static_cast<int>(picks.size());
    std::vector<std::pair<int, int> > best;
    std::vector<bool> take;
    std::vector<int> prev;
    for (int i = 0; i <= n; i += 1) {
        best.push_back(std::make_pair(0, 0));
        take.push_back(false);
    }
    int i = 0;
    while (i < n) {
        int p = i - 1;
        while (p >= 0) {
            if (endOf(picks[static_cast<size_t>(p)]) <= picks[static_cast<size_t>(i)].start) {
                break;
            }
            p -= 1;
        }
        prev.push_back(p);
        std::pair<int, int> skip = best[static_cast<size_t>(i)];
        std::pair<int, int> cand = best[static_cast<size_t>(p + 1)];
        cand.first += picks[static_cast<size_t>(i)].priority;
        cand.second += picks[static_cast<size_t>(i)].duration;
        if (cand.first > skip.first || (cand.first == skip.first && cand.second < skip.second)) {
            best[static_cast<size_t>(i + 1)] = cand;
            take[static_cast<size_t>(i + 1)] = true;
        } else {
            best[static_cast<size_t>(i + 1)] = skip;
        }
        i += 1;
    }
    PlanResult result;
    result.total = best[static_cast<size_t>(n)].first;
    int at = n;
    while (at > 0) {
        if (take[static_cast<size_t>(at)]) {
            result.chosen.push_back(picks[static_cast<size_t>(at - 1)]);
            at = prev[static_cast<size_t>(at - 1)] + 1;
        } else {
            at -= 1;
        }
    }
    std::sort(result.chosen.begin(), result.chosen.end(), planLess);
    return result;
}
