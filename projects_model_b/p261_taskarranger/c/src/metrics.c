#include "common.h"

static int cmp_priority(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

void met_compute(Task **tasks, size_t count, Metrics *out)
{
    int64_t priorities[MAX_TASKS];
    int64_t priority_total = 0;
    size_t i = 0;
    memset(out, 0, sizeof(*out));
    out->total = (int64_t)count;
    for (i = 0; i < count; ++i) {
        priorities[i] = tasks[i]->priority;
        priority_total += tasks[i]->priority;
        out->duration += tasks[i]->duration;
        if (strcmp(tasks[i]->status, "PENDING") == 0) {
            out->pending += 1;
        }
    }
    out->planned = out->total - out->pending;
    if (count > 0) {
        int64_t rank = 0;
        qsort(priorities, count, sizeof(int64_t), cmp_priority);
        out->average = priority_total / (int64_t)count;
        out->median = priorities[(count - 1) / 2];
        rank = (90 * (int64_t)count + 99) / 100;
        out->p90 = priorities[rank - 1];
    }
}

void met_print_report(Task **tasks, size_t count)
{
    Metrics metrics;
    met_compute(tasks, count, &metrics);
    printf("REPORT total=%" PRId64 " pending=%" PRId64 " planned=%" PRId64 "\n",
           metrics.total, metrics.pending, metrics.planned);
    printf("DURATION total=%" PRId64 "\n", metrics.duration);
    printf("PRIORITY avg=%" PRId64 " median=%" PRId64 " p90=%" PRId64 "\n",
           metrics.average, metrics.median, metrics.p90);
}
