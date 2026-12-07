#include "common.h"

static int srch_task_cmp(const Task *a, const Task *b) {
    if (a->pri != b->pri) {
        return a->pri > b->pri ? -1 : 1;
    }
    if (a->dur != b->dur) {
        return a->dur < b->dur ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

size_t srch_select_plan(const Registry *registry, int64_t day, int64_t limit, const Task **out) {
    if (limit <= 0) {
        return 0;
    }
    size_t cap = (size_t)limit;
    if (cap > MAX_PLAN) {
        cap = MAX_PLAN;
    }
    size_t count = 0;
    for (size_t index = 0; index < registry->count; index++) {
        const Task *task = registry->items[index];
        if (task->day != day || task->state == ST_SKIPPED) {
            continue;
        }
        size_t pos = 0;
        while (pos < count && srch_task_cmp(out[pos], task) <= 0) {
            pos++;
        }
        if (pos >= cap) {
            continue;
        }
        size_t last = count < cap ? count : cap - 1;
        for (size_t move = last; move > pos; move--) {
            out[move] = out[move - 1];
        }
        out[pos] = task;
        if (count < cap) {
            count++;
        }
    }
    return count;
}

PlanResult srch_build_plan(const Task *const *tasks, size_t count) {
    PlanResult plan;
    memset(&plan, 0, sizeof(plan));
    if (count == 0) {
        return plan;
    }
    if (count > MAX_PLAN) {
        count = MAX_PLAN;
    }
    int64_t base = tasks[0]->start;
    for (size_t index = 0; index < count; index++) {
        if (tasks[index]->start < base) {
            base = tasks[index]->start;
        }
    }
    int64_t cursor = base;
    int64_t pri_total = 0;
    for (size_t index = 0; index < count; index++) {
        plan.slots[index].task = tasks[index];
        plan.slots[index].at = cursor;
        cursor += tasks[index]->dur;
        pri_total += tasks[index]->pri;
    }
    plan.count = (int)count;
    plan.total = cursor - base;
    plan.finish = cursor;
    plan.score = (pri_total * 100) / (int64_t)count;
    return plan;
}

int64_t srch_task_score(const Task *task) {
    if (task->state == ST_DONE) {
        return task->pri * 100 + task->dur / 10;
    }
    if (task->state == ST_PENDING) {
        return task->pri * 10;
    }
    return 0;
}

size_t srch_leaderboard(const Registry *registry, int64_t limit, bool has_day, int64_t day_filter, RankRow *rows) {
    int64_t days[7];
    size_t day_count = 0;
    for (size_t index = 0; index < registry->count; index++) {
        int64_t day = registry->items[index]->day;
        if (has_day && day != day_filter) {
            continue;
        }
        bool seen = false;
        for (size_t slot = 0; slot < day_count; slot++) {
            if (days[slot] == day) {
                seen = true;
                break;
            }
        }
        if (!seen && day_count < 7) {
            days[day_count++] = day;
        }
    }
    for (size_t slot = 0; slot < day_count; slot++) {
        RankRow row;
        memset(&row, 0, sizeof(row));
        row.day = days[slot];
        for (size_t index = 0; index < registry->count; index++) {
            const Task *task = registry->items[index];
            if (task->day != row.day) {
                continue;
            }
            row.score += srch_task_score(task);
            if (task->state == ST_DONE) {
                row.done++;
            }
            row.total++;
        }
        rows[slot] = row;
    }
    for (size_t index = 1; index < day_count; index++) {
        RankRow moving = rows[index];
        size_t pos = index;
        while (pos > 0 && (rows[pos - 1].score < moving.score
                || (rows[pos - 1].score == moving.score && rows[pos - 1].day > moving.day))) {
            rows[pos] = rows[pos - 1];
            pos--;
        }
        rows[pos] = moving;
    }
    if (limit <= 0) {
        return 0;
    }
    if ((int64_t)day_count > limit) {
        return (size_t)limit;
    }
    return day_count;
}

void srch_print_plan(int64_t day, const PlanResult *plan) {
    printf("OK PLAN day=%" PRId64 " count=%d total=%" PRId64 " finish=%" PRId64
           " score=%" PRId64 "\n", day, plan->count, plan->total, plan->finish, plan->score);
    for (int index = 0; index < plan->count; index++) {
        const PlanSlot *slot = &plan->slots[index];
        printf("SLOT %d %s at=%" PRId64 " dur=%" PRId64 " pri=%" PRId64 "\n",
               index + 1, slot->task->id, slot->at, slot->task->dur, slot->task->pri);
    }
}

void srch_print_leaderboard(const RankRow *rows, size_t count) {
    printf("OK LEADERBOARD count=%" PRId64 "\n", (int64_t)count);
    for (size_t index = 0; index < count; index++) {
        printf("RANK %" PRIu64 " day=%" PRId64 " score=%" PRId64 " done=%" PRId64
               " total=%" PRId64 "\n", (uint64_t)(index + 1), rows[index].day,
               rows[index].score, rows[index].done, rows[index].total);
    }
}
