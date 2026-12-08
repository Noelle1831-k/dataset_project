#include "common.h"

const char *task_status(const DomTask *task) {
    return task->done >= task->estimate ? "DONE" : "OPEN";
}

bool task_is_open(const DomTask *task) {
    return task->done < task->estimate;
}

bool task_is_done(const DomTask *task) {
    return task->done >= task->estimate;
}

int64_t task_ratio_bp(const DomTask *task) {
    if (task->estimate <= 0 || task->done >= task->estimate) {
        return 10000;
    }
    return task->done * 10000 / task->estimate;
}

void habit_record(DomHabit *habit, const char *action) {
    if (strcmp(action, "check") == 0) {
        habit->checks += 1;
        habit->streak += 1;
        if (habit->streak > habit->best) {
            habit->best = habit->streak;
        }
    } else {
        habit->streak = 0;
    }
}

int64_t slot_end(const DomSlot *slot) {
    return slot->start + slot->minutes;
}
