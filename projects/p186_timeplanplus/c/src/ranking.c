#include "app.h"

static void swap_rows(Row *left, Row *right) {
    Row temporary = *left;
    *left = *right;
    *right = temporary;
}

int top_compare(const Row *left, const Row *right) {
    if (left->task.prio != right->task.prio) {
        return left->task.prio > right->task.prio ? -1 : 1;
    }
    const long long left_score = (long long)left->task.done * (long long)right->task.dur;
    const long long right_score = (long long)right->task.done * (long long)left->task.dur;
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->task.deadline != right->task.deadline) {
        return left->task.deadline < right->task.deadline ? -1 : 1;
    }
    const int order = strcmp(left->id, right->id);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

void rank_tasks(Row *rows, int count) {
    for (int index = 1; index < count; index += 1) {
        int probe = index;
        while (probe > 0 && top_compare(&rows[probe - 1], &rows[probe]) > 0) {
            swap_rows(&rows[probe - 1], &rows[probe]);
            probe -= 1;
        }
    }
}

static int plan_compare(const Row *left, const Row *right) {
    if (left->task.prio != right->task.prio) {
        return left->task.prio > right->task.prio ? -1 : 1;
    }
    if (left->task.deadline != right->task.deadline) {
        return left->task.deadline < right->task.deadline ? -1 : 1;
    }
    const int order = strcmp(left->id, right->id);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

void sort_for_plan(Row *rows, int count) {
    for (int index = 1; index < count; index += 1) {
        int probe = index;
        while (probe > 0 && plan_compare(&rows[probe - 1], &rows[probe]) > 0) {
            swap_rows(&rows[probe - 1], &rows[probe]);
            probe -= 1;
        }
    }
}

void pick_within(const Row *rows, int count, int budget, PlanResult *result) {
    memset(result, 0, sizeof(PlanResult));
    int cursor = 0;
    for (int index = 0; index < count; index += 1) {
        const Row *row = &rows[index];
        if (row->left <= budget - result->used) {
            Placed *placed = &result->placed[result->placed_len];
            memcpy(placed->id, row->id, strlen(row->id) + 1);
            placed->cursor = cursor;
            placed->left = row->left;
            result->placed_len += 1;
            cursor += row->left;
            result->used += row->left;
        } else if (result->skipped_len < MAX_TASKS) {
            result->skipped[result->skipped_len] = *row;
            result->skipped_len += 1;
        }
    }
}
