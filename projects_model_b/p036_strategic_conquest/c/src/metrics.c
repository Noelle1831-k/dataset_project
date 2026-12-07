#include "common.h"

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_summary(const int64_t *scores, int count, Summary *summary) {
    memset(summary, 0, sizeof(*summary));
    if (count <= 0) return;
    int64_t ordered[MAX_OWNERS];
    for (int i = 0; i < count; i++) {
        ordered[i] = scores[i];
        summary->total += scores[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_scores);
    summary->mean = summary->total / count;
    summary->median = ordered[(count - 1) / 2];
    summary->p90 = ordered[(count - 1) * 90 / 100];
}

void met_province(const Province *province, char *buffer, size_t size) {
    snprintf(buffer, size, "PROVINCE id=%s owner=%s terrain=%s garrison=%" PRId64 " value=%" PRId64 " status=%s",
             province->pid, province->owner, province->terrain, province->garrison,
             province->value, dom_status(province));
}

void met_rank(int position, const OwnerRank *row, char *buffer, size_t size) {
    snprintf(buffer, size,
             "RANK rank=%d owner=%s score=%" PRId64 " provinces=%" PRId64 " armies=%" PRId64
             " strength=%" PRId64 " garrison=%" PRId64,
             position, row->owner, row->score, row->provinces, row->armies,
             row->strength, row->garrison);
}

void met_header(int64_t provinces, int64_t armies, int ranking_count, const Summary *summary,
                char *buffer, size_t size) {
    snprintf(buffer, size,
             "OK REPORT owners=%d provinces=%" PRId64 " armies=%" PRId64 " mean_score=%" PRId64
             " median_score=%" PRId64 " p90_score=%" PRId64,
             ranking_count, provinces, armies, summary->mean, summary->median, summary->p90);
}
