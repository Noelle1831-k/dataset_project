#include "common.h"

const char *dom_status(int progress)
{
    if (progress == 0) {
        return "PENDING";
    }
    if (progress >= 100) {
        return "DONE";
    }
    return "ACTIVE";
}

void dom_make(Task *task, const char *id, const char *owner, int priority, int effort, int due)
{
    memset(task, 0, sizeof(Task));
    strcpy(task->id, id);
    strcpy(task->owner, owner);
    task->priority = priority;
    task->effort = effort;
    task->due = due;
    task->progress = 0;
}

static bool invariant(const Task *task)
{
    if (task->id[0] == '\0' || task->owner[0] == '\0') {
        return false;
    }
    if (task->priority < 1 || task->priority > 5) {
        return false;
    }
    if (task->effort < 15 || task->effort > 480) {
        return false;
    }
    if (task->due < 1 || task->due > 365) {
        return false;
    }
    return task->progress >= 0 && task->progress <= 100;
}

bool dom_update(Task *task, const Changes *changes)
{
    Task candidate = *task;
    if (changes->has_priority) candidate.priority = changes->priority;
    if (changes->has_effort) candidate.effort = changes->effort;
    if (changes->has_due) candidate.due = changes->due;
    if (changes->has_progress) candidate.progress = changes->progress;
    if (!invariant(&candidate)) {
        return false;
    }
    *task = candidate;
    return true;
}
