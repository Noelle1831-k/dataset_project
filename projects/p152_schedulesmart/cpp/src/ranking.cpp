#include "app.hpp"

int compositeScore(const Task &task) {
    int urgency = HORIZON_DAYS - task.deadline;
    int room = DURATION_LIMIT - task.dur;
    return task.prio * 100000 + urgency * 100 + room;
}

bool urgencyLess(const Task &first, const Task &second) {
    if (first.deadline != second.deadline) {
        return first.deadline < second.deadline;
    }
    if (first.prio != second.prio) {
        return first.prio > second.prio;
    }
    return first.id < second.id;
}

static bool scoredLess(const Scored &first, const Scored &second) {
    if (first.score != second.score) {
        return first.score > second.score;
    }
    return first.id < second.id;
}

static bool slotLess(const Slot &first, const Slot &second) {
    if (first.day != second.day) {
        return first.day < second.day;
    }
    if (first.start != second.start) {
        return first.start < second.start;
    }
    return first.id < second.id;
}

static bool lateLess(const Task &first, const Task &second) {
    if (first.deadline != second.deadline) {
        return first.deadline < second.deadline;
    }
    return first.id < second.id;
}

std::vector<Scored> ranked(const std::vector<Task> &items, int limit) {
    std::vector<Scored> scored;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        Scored row;
        row.score = compositeScore(items[i]);
        row.id = items[i].id;
        scored.push_back(row);
    }
    std::sort(scored.begin(), scored.end(), scoredLess);
    if ((int)scored.size() > limit) {
        scored.resize(limit);
    }
    return scored;
}

PlanResult planSchedule(const std::vector<Task> &items, int capacity) {
    PlanResult result;
    result.usedDays = 0;
    std::vector<Task> candidates = items;
    std::sort(candidates.begin(), candidates.end(), urgencyLess);
    std::vector<int> used(HORIZON_DAYS + 2, 0);
    for (std::size_t i = 0; i < candidates.size(); i += 1) {
        const Task &task = candidates[i];
        int day = nextFreeDay(used, task.deadline, task.dur, capacity);
        if (day == 0) {
            result.late.push_back(task);
            continue;
        }
        Slot slot;
        slot.day = day;
        slot.start = used[day] + 1;
        slot.end = slot.start + task.dur - 1;
        slot.id = task.id;
        used[day] += task.dur;
        result.assignments.push_back(slot);
    }
    std::sort(result.assignments.begin(), result.assignments.end(), slotLess);
    std::sort(result.late.begin(), result.late.end(), lateLess);
    for (int day = 1; day <= HORIZON_DAYS; day += 1) {
        if (used[day] > 0) {
            result.usedDays += 1;
        }
    }
    return result;
}
