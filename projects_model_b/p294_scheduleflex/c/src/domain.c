#include "common.h"

Task dom_task_make(const char *id, const char *name, int64_t prio, int64_t dur,
                   int64_t deadline) {
    Task task;
    memset(&task, 0, sizeof(task));
    strncpy(task.id, id, MAX_ID);
    strncpy(task.name, name, MAX_ID);
    task.id[MAX_ID] = '\0';
    task.name[MAX_ID] = '\0';
    task.prio = prio;
    task.dur = dur;
    task.deadline = deadline;
    task.start = -1;
    return task;
}

bool dom_scheduled(const Task *task) {
    return task->start >= 0;
}

int64_t dom_end(const Task *task) {
    return task->start < 0 ? -1 : task->start + task->dur;
}

const char *dom_status(const Task *task) {
    return dom_scheduled(task) ? "SCHEDULED" : "UNSCHEDULED";
}

bool dom_valid_values(const char *name, int64_t prio, int64_t dur, int64_t deadline) {
    return name[0] != '\0' && prio >= PRIORITY_MIN && prio <= PRIORITY_MAX &&
           dur >= DURATION_MIN && dur <= DURATION_MAX && deadline >= 0 &&
           deadline <= HORIZON_END;
}

bool dom_valid_window(int64_t begin, int64_t end) {
    return begin >= 0 && begin < end && end <= HORIZON_END;
}

bool dom_fits_window(int64_t start, int64_t dur, int64_t begin, int64_t end) {
    return start >= begin && start + dur <= end;
}

bool dom_overlaps(int64_t start, int64_t dur, int64_t other_start, int64_t other_dur) {
    return start < other_start + other_dur && other_start < start + dur;
}

bool dom_conflicts(const Registry *registry, int64_t start, int64_t dur,
                   const char *exclude_id) {
    size_t index;
    for (index = 0; index < registry->count; index++) {
        const Task *other = &registry->tasks[index];
        if (dom_scheduled(other) && strcmp(other->id, exclude_id) != 0 &&
            dom_overlaps(start, dur, other->start, other->dur)) {
            return true;
        }
    }
    return false;
}
