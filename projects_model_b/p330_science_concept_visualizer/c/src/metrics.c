#include "common.h"

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_summary(const int64_t *scores, int count, ReportSummary *summary) {
    memset(summary, 0, sizeof(*summary));
    summary->count = count;
    if (count == 0) {
        return;
    }
    int64_t ordered[REG_MAX_CONCEPTS];
    for (int index = 0; index < count; ++index) {
        ordered[index] = scores[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_scores);
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += ordered[index];
    }
    summary->mean = total / count;
    int middle = count / 2;
    if (count % 2 == 1) {
        summary->median = ordered[middle];
    } else {
        summary->median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    int p90_index = (count * 9 + 9) / 10 - 1;
    if (p90_index >= count) {
        p90_index = count - 1;
    }
    summary->p90 = ordered[p90_index];
    summary->maximum = ordered[count - 1];
    summary->minimum = ordered[0];
}

void met_report(const Registry *registry, ReportSummary *summary) {
    int64_t scores[REG_MAX_CONCEPTS];
    for (int index = 0; index < registry->count; ++index) {
        scores[index] = dom_score(&registry->items[index]);
    }
    met_summary(scores, registry->count, summary);
    summary->fields = reg_field_count(registry);
}

void met_format_concept(const Concept *concept, char *buffer, size_t size) {
    snprintf(buffer, size, "CONCEPT %s %s %" PRId64 " %" PRId64 " %" PRId64 " %s",
             concept->concept_id, concept->field_name, concept->difficulty,
             concept->depth, dom_score(concept), concept->title);
}

void met_format_report(const ReportSummary *summary, char *buffer, size_t size) {
    snprintf(buffer, size,
             "REPORT count=%d fields=%d avgScore=%" PRId64
             " medianScore=%" PRId64 " p90Score=%" PRId64
             " maxScore=%" PRId64 " minScore=%" PRId64,
             summary->count, summary->fields, summary->mean, summary->median,
             summary->p90, summary->maximum, summary->minimum);
}
