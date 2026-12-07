#include "common.h"

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    return (left > right) - (left < right);
}

void met_compute(const Registry *reg, MetricSummary *out) {
    memset(out, 0, sizeof(*out));
    out->count = reg_size(reg);
    out->done = reg_done_count(reg);
    out->open = out->count - out->done;
    out->total_duration = reg_total_duration(reg);
    if (out->count == 0) {
        return;
    }
    int scores[TASK_CAP];
    for (size_t index = 0; index < out->count; ++index) {
        scores[index] = dom_score(&reg->tasks[index]);
    }
    qsort(scores, out->count, sizeof(int), compare_scores);
    size_t middle = out->count / 2;
    out->median_score = scores[middle];
    if (out->count % 2 == 0) {
        out->median_score = (scores[middle - 1] + scores[middle]) / 2;
    }
    int rank = (int)(((out->count * 90 + 99) / 100) - 1);
    if (rank < 0) rank = 0;
    if ((size_t)rank >= out->count) rank = (int)out->count - 1;
    out->p90_score = scores[rank];
    int64_t total = reg_total_score(reg);
    out->mean_score = (int)(total / (int64_t)out->count);
    out->completion_bp = (int)(out->done * 10000 / out->count);
}

void met_format_report(const MetricSummary *summary, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT count=%zu open=%zu done=%zu total_duration=%d "
             "mean_score=%d median_score=%d p90_score=%d completion_bp=%d",
             summary->count, summary->open, summary->done,
             summary->total_duration, summary->mean_score,
             summary->median_score, summary->p90_score,
             summary->completion_bp);
}

void met_format_row(const Task *task, char *out, size_t cap) {
    snprintf(out, cap, "ROW %s %s %d %d %d %d %s %d %d",
             task->id, task->title, task->priority, task->duration,
             task->start, dom_end(task), dom_status_name(task->status),
             task->progress, dom_score(task));
}

void met_format_rank(int rank, const Task *task, char *out, size_t cap) {
    snprintf(out, cap, "RANK %d %s %d", rank, task->id, dom_score(task));
}
