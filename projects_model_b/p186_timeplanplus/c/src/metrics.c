#include "common.h"

typedef struct Metrics {
    int64_t tasks;
    int64_t open;
    int64_t done;
    int64_t progress_bp;
    int64_t priority_mean_x100;
    int64_t priority_median;
    int64_t habits;
    int64_t checks;
    int64_t best_streak;
    int64_t slots;
    int64_t slot_minutes;
} Metrics;

static int compare_priority(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static Metrics summarize(const Registry *reg) {
    Metrics m;
    int64_t priorities[MAX_TASKS];
    int64_t estimates = 0;
    int64_t completed = 0;
    int i;
    memset(&m, 0, sizeof(m));
    m.tasks = reg->n_tasks;
    for (i = 0; i < reg->n_tasks; ++i) {
        const DomTask *task = &reg->tasks[i];
        estimates += task->estimate;
        completed += task->done < task->estimate
                         ? task->done
                         : task->estimate;
        priorities[i] = task->priority;
        if (task_is_done(task)) {
            ++m.done;
        } else {
            ++m.open;
        }
    }
    if (estimates > 0) {
        m.progress_bp = completed * 10000 / estimates;
    }
    if (m.tasks > 0) {
        int64_t total = 0;
        for (i = 0; i < reg->n_tasks; ++i) {
            total += priorities[i];
        }
        m.priority_mean_x100 = total * 100 / m.tasks;
        qsort(priorities, (size_t)m.tasks, sizeof(priorities[0]),
              compare_priority);
        m.priority_median = priorities[(m.tasks - 1) / 2];
    }
    m.habits = reg->n_habits;
    for (i = 0; i < reg->n_habits; ++i) {
        m.checks += reg->habits[i].checks;
        if (reg->habits[i].best > m.best_streak) {
            m.best_streak = reg->habits[i].best;
        }
    }
    m.slots = reg->n_slots;
    for (i = 0; i < reg->n_slots; ++i) {
        m.slot_minutes += reg->slots[i].minutes;
    }
    return m;
}

void op_report(const Registry *reg, const LexPairs *pairs, OutBuf *out) {
    Metrics m;
    char line[OUT_COLS];
    if (pairs->n != 0) {
        out_error(out, "SYNTAX");
        return;
    }
    m = summarize(reg);
    snprintf(line, sizeof(line),
             "REPORT tasks=%" PRId64 " open=%" PRId64 " done=%" PRId64
             " progress_bp=%" PRId64 " priority_mean_x100=%" PRId64
             " priority_median=%" PRId64 " habits=%" PRId64
             " checks=%" PRId64 " best_streak=%" PRId64
             " slots=%" PRId64 " slot_minutes=%" PRId64,
             m.tasks, m.open, m.done, m.progress_bp,
             m.priority_mean_x100, m.priority_median, m.habits,
             m.checks, m.best_streak, m.slots, m.slot_minutes);
    out_add(out, line);
}
