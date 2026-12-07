#include "app.h"

int composite_score(const Task *task) {
    int urgency = HORIZON_DAYS - task->deadline;
    int room = DURATION_LIMIT - task->dur;
    return task->prio * 100000 + urgency * 100 + room;
}

bool urgency_less(const Task *first, const Task *second) {
    if (first->deadline != second->deadline) {
        return first->deadline < second->deadline;
    }
    if (first->prio != second->prio) {
        return first->prio > second->prio;
    }
    return strcmp(first->id, second->id) < 0;
}

static int compare_task_order(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (urgency_less(first, second)) {
        return -1;
    }
    if (urgency_less(second, first)) {
        return 1;
    }
    return 0;
}

static int compare_scored_order(const void *left, const void *right) {
    const Scored *first = (const Scored *)left;
    const Scored *second = (const Scored *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

static int compare_slot_order(const void *left, const void *right) {
    const Slot *first = (const Slot *)left;
    const Slot *second = (const Slot *)right;
    if (first->day != second->day) {
        return first->day < second->day ? -1 : 1;
    }
    if (first->start != second->start) {
        return first->start < second->start ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

static int compare_late_order(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->deadline != second->deadline) {
        return first->deadline < second->deadline ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

void ranked(const Store *store, int limit, Scored *out, int *out_count) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        out[count].score = composite_score(&store->items[i]);
        strcpy(out[count].id, store->items[i].id);
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Scored), compare_scored_order);
    if (count > limit) {
        count = limit;
    }
    *out_count = count;
}

void plan_schedule(const Store *store, int capacity, PlanResult *out) {
    Task candidates[MAX_TASKS];
    int count = store->count;
    int used[HORIZON_DAYS + 2];
    for (int i = 0; i < count; i += 1) {
        candidates[i] = store->items[i];
    }
    for (int day = 0; day <= HORIZON_DAYS + 1; day += 1) {
        used[day] = 0;
    }
    qsort(candidates, (size_t)count, sizeof(Task), compare_task_order);
    out->assign_count = 0;
    out->late_count = 0;
    out->used_days = 0;
    for (int i = 0; i < count; i += 1) {
        const Task *task = &candidates[i];
        int day = next_free_day(used, task->deadline, task->dur, capacity);
        if (day == 0) {
            out->late[out->late_count] = *task;
            out->late_count += 1;
            continue;
        }
        Slot *slot = &out->assignments[out->assign_count];
        slot->day = day;
        slot->start = used[day] + 1;
        slot->end = slot->start + task->dur - 1;
        strcpy(slot->id, task->id);
        used[day] += task->dur;
        out->assign_count += 1;
    }
    qsort(out->assignments, (size_t)out->assign_count, sizeof(Slot), compare_slot_order);
    qsort(out->late, (size_t)out->late_count, sizeof(Task), compare_late_order);
    for (int day = 1; day <= HORIZON_DAYS; day += 1) {
        if (used[day] > 0) {
            out->used_days += 1;
        }
    }
}
