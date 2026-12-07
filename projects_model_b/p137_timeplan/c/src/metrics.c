#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[MAX_TASKS];
    for (int index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static int met_top_better(const Task *candidate, const Task *current) {
    if (candidate->priority != current->priority) {
        return candidate->priority > current->priority;
    }
    if (candidate->spent != current->spent) {
        return candidate->spent > current->spent;
    }
    return strcmp(candidate->id, current->id) < 0;
}

void met_report(const Registry *reg) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int64_t spent[MAX_TASKS];
    for (int index = 0; index < reg->count; index++) {
        Task *task = (Task *)&reg->items[index];
        stats.count++;
        stats.total_est += task->est;
        stats.total_spent += task->spent;
        spent[index] = task->spent;
        TaskStatus status = dom_status(task);
        if (status == STATUS_DONE) {
            stats.done++;
        } else if (status == STATUS_PLANNED) {
            stats.planned++;
        } else {
            stats.open++;
        }
        if (!stats.has_top || met_top_better(task, &stats.top)) {
            dom_copy_task(&stats.top, task);
            stats.has_top = 1;
        }
    }
    stats.mean = stats.count > 0 ? stats.total_spent / stats.count : 0;
    stats.median = met_median(spent, (int)stats.count);
    stats.util = stats.total_est > 0 ? (stats.total_spent * 10000) / stats.total_est : 0;
    stats.completion = stats.count > 0 ? (stats.done * 10000) / stats.count : 0;
    printf("REPORT count=%" PRId64 " done=%" PRId64 " planned=%" PRId64 " open=%" PRId64 "\n",
           stats.count, stats.done, stats.planned, stats.open);
    printf("REPORT total_est=%" PRId64 " total_spent=%" PRId64 " mean=%" PRId64
           " median=%" PRId64 " util_bp=%" PRId64 " completion_bp=%" PRId64 "\n",
           stats.total_est, stats.total_spent, stats.mean, stats.median,
           stats.util, stats.completion);
    if (stats.has_top) {
        printf("REPORT top=%s priority=%" PRId64 " spent=%" PRId64 "\n",
               stats.top.id, stats.top.priority, stats.top.spent);
    } else {
        printf("REPORT top=- priority=0 spent=0\n");
    }
}

void met_render_task(const Task *task) {
    printf("TASK id=%s title=%s priority=%" PRId64 " est=%" PRId64 " spent=%" PRId64
           " status=%s deadline=%" PRId64 " start=%" PRId64 " len=%" PRId64 "\n",
           task->id, task->title, task->priority, task->est, task->spent,
           dom_status_name(dom_status(task)), task->deadline, task->start, task->length);
}

const char *met_error_text(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG:
            return "ERR ARG";
        case ST_NOT_FOUND:
            return "ERR NOTFOUND";
        case ST_DUP:
            return "ERR DUP";
        case ST_CONFLICT:
            return "ERR CONFLICT";
        case ST_RANGE:
            return "ERR RANGE";
        case ST_SYNTAX:
            return "ERR SYNTAX";
        case ST_CMD:
            return "ERR CMD";
        default:
            return "";
    }
}
