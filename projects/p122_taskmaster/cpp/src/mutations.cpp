#include "app.hpp"
#include <algorithm>

namespace mutations {
std::string add_task(Store &store, int tid, const std::string &name,
                     int priority, int duration, int deadline) {
    if (store.find(tid) != NULL) {
        return "EXISTS";
    }
    if (store.size() >= 200) {
        return "ARG";
    }
    Task task(tid, name, priority, duration, deadline);
    if (!store.add(task)) {
        return "ARG";
    }
    return "";
}

std::string update_task(Store &store, int tid, int priority, int duration, int deadline) {
    Task *task = store.find(tid);
    if (task == NULL) {
        return "MISSING";
    }
    if (task->status == 2) {
        return "STATE";
    }
    task->priority = priority;
    task->duration = duration;
    task->deadline = deadline;
    task->status = 0;
    task->start = 0;
    task->finish = 0;
    return "";
}

std::string done_task(Store &store, int tid, int actual) {
    Task *task = store.find(tid);
    if (task == NULL) {
        return "MISSING";
    }
    if (task->status == 2) {
        return "STATE";
    }
    bool was_scheduled = task->status == 1;
    task->status = 2;
    if (was_scheduled) {
        task->finish = task->start + actual;
    } else {
        task->finish = actual;
    }
    return "";
}

std::string delete_task(Store &store, int tid) {
    if (!store.remove(tid)) {
        return "MISSING";
    }
    return "";
}

void schedule_tasks(Store &store, int start, ScheduleResult &result) {
    std::vector<int> pending;
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        if (store.tasks[i].status == 0) {
            pending.push_back(store.tasks[i].tid);
        }
    }
    std::sort(pending.begin(), pending.end(), [&store](int left, int right) {
        return ranking::compare_tasks(*store.find(left), *store.find(right)) < 0;
    });
    result.slots.clear();
    result.missed = 0;
    result.cursor = start;
    for (std::size_t i = 0; i < pending.size(); i += 1) {
        Task *task = store.find(pending[i]);
        int finish = result.cursor + task->duration;
        if (finish <= task->deadline) {
            task->status = 1;
            task->start = result.cursor;
            task->finish = finish;
            result.cursor = finish;
            result.slots.push_back(*task);
        } else {
            result.missed += 1;
        }
    }
}
}
