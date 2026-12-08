#include "common.h"

static const char *const CATEGORIES[] = {"WORK", "LEARN", "HEALTH", "PERSONAL"};
static const char *const STATUSES[] = {"ACTIVE", "DONE"};

bool dom_is_category(const char *text) {
    for (size_t i = 0; i < sizeof(CATEGORIES) / sizeof(CATEGORIES[0]); ++i) {
        if (strcmp(text, CATEGORIES[i]) == 0) return true;
    }
    return false;
}

bool dom_is_status(const char *text) {
    for (size_t i = 0; i < sizeof(STATUSES) / sizeof(STATUSES[0]); ++i) {
        if (strcmp(text, STATUSES[i]) == 0) return true;
    }
    return false;
}

int dom_slot_end(const Task *task) {
    return task->slot_start < 0 ? -1 : task->slot_start + task->duration;
}

int dom_slack(const Task *task) {
    return task->window_end - task->window_start - task->duration;
}

bool dom_occupies(const Task *task) {
    return strcmp(task->status, "ACTIVE") == 0 && task->slot_start >= 0;
}

bool dom_overlaps(int start_a, int end_a, int start_b, int end_b) {
    return start_a < end_b && start_b < end_a;
}

StatusCode dom_validate(const Task *task) {
    if (!dom_is_category(task->category) || !dom_is_status(task->status) ||
        task->duration > task->window_end - task->window_start) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
