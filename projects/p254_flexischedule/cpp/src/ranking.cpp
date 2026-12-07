#include "app.hpp"

static bool flexLess(const Task &a, const Task &b) {
    if (a.prio != b.prio) {
        return a.prio > b.prio;
    }
    if (a.dur != b.dur) {
        return a.dur > b.dur;
    }
    return a.tid < b.tid;
}

std::vector<Task> rankCandidates(Store &store) {
    std::vector<Task> fixed;
    std::vector<Task> flex;
    for (int i = 0; i < (int)store.tasks.size(); i++) {
        Task task = store.tasks[i];
        if (task.fixed == 1) {
            fixed.push_back(task);
        } else {
            flex.push_back(task);
        }
    }
    std::sort(fixed.begin(), fixed.end(), [](const Task &a, const Task &b) {
        return a.tid < b.tid;
    });
    std::sort(flex.begin(), flex.end(), flexLess);
    std::vector<Task> queue;
    for (int i = 0; i < (int)fixed.size(); i++) {
        queue.push_back(fixed[i]);
    }
    for (int i = 0; i < (int)flex.size(); i++) {
        queue.push_back(flex[i]);
    }
    return queue;
}

bool fits(int work, int used, int brk, int dur, int placedCount) {
    int cost = placedCount == 0 ? dur : brk + dur;
    return used + cost <= work;
}

std::vector<std::string> renderPlan(Store &store) {
    std::vector<Task> queue = rankCandidates(store);
    std::vector<std::vector<int> > placed;
    int used = 0;
    for (int i = 0; i < (int)queue.size(); i++) {
        const Task &task = queue[i];
        if (fits(store.work, used, store.brk, task.dur, (int)placed.size())) {
            int start = used;
            if (!placed.empty()) {
                start += store.brk;
            }
            int end = start + task.dur;
            std::vector<int> row;
            row.push_back(task.tid);
            row.push_back(start);
            row.push_back(end);
            placed.push_back(row);
            used = end;
        } else {
            continue;
        }
    }
    int left = store.work - used;
    if (left < 0) {
        left = 0;
    }
    std::vector<std::string> lines;
    lines.push_back("PLAN " + std::to_string((int)placed.size()) + " " +
                    std::to_string(used) + " " + std::to_string(left));
    for (int i = 0; i < (int)placed.size(); i++) {
        lines.push_back("S " + std::to_string(placed[i][0]) + " " +
                        std::to_string(placed[i][1]) + " " + std::to_string(placed[i][2]));
    }
    return lines;
}

std::vector<Task> topK(Store &store, int k) {
    std::vector<Task> queue = rankCandidates(store);
    std::vector<Task> picked;
    int limit = k;
    if (limit > (int)queue.size()) {
        limit = (int)queue.size();
    }
    int idx = 0;
    while (idx < limit) {
        picked.push_back(queue[idx]);
        idx += 1;
    }
    return picked;
}
