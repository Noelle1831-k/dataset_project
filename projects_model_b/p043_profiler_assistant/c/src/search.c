#include "common.h"

typedef struct {
    int64_t score;
    Profile profile;
} ScoreRow;

static const char *srch_sort_field = NULL;

static int srch_id_compare(const void *left, const void *right) {
    const Profile *a = left;
    const Profile *b = right;
    return strcmp(a->id, b->id);
}

static int srch_metric_compare(const void *left, const void *right) {
    const Profile *a = left;
    const Profile *b = right;
    int64_t difference = dom_metric(a, srch_sort_field) - dom_metric(b, srch_sort_field);
    if (difference != 0) {
        return difference < 0 ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int srch_score_compare(const void *left, const void *right) {
    const ScoreRow *a = left;
    const ScoreRow *b = right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->profile.id, b->profile.id);
}

void srch_filter(const Registry *registry, const Request *request, Output *out) {
    size_t count = 0;
    Profile *records = reg_sorted(registry, &count);
    size_t matched = 0;
    for (size_t index = 0; index < count; ++index) {
        int64_t value = dom_metric(&records[index], request->field);
        if (value >= request->minv && value <= request->maxv) {
            records[matched] = records[index];
            matched += 1;
        }
    }
    if (strcmp(request->sort, "id") == 0) {
        qsort(records, matched, sizeof(Profile), srch_id_compare);
    } else {
        srch_sort_field = request->sort;
        qsort(records, matched, sizeof(Profile), srch_metric_compare);
        srch_sort_field = NULL;
    }
    size_t shown = matched;
    if (request->top > 0 && (size_t)request->top < shown) {
        shown = (size_t)request->top;
    }
    met_add(out, "OK FILTER count=%zu shown=%zu", matched, shown);
    for (size_t index = 0; index < shown; ++index) {
        const Profile *profile = &records[index];
        met_add(out, "ROW id=%s cpu=%" PRId64 " mem=%" PRId64 " io=%" PRId64
                    " calls=%" PRId64, profile->id, profile->cpu, profile->mem,
                profile->io, profile->calls);
    }
    free(records);
}

void srch_leaderboard(const Registry *registry, const Request *request, Output *out) {
    size_t count = 0;
    Profile *records = reg_sorted(registry, &count);
    size_t shown = count;
    if (request->top > 0 && (size_t)request->top < shown) {
        shown = (size_t)request->top;
    }
    met_add(out, "OK LEADERBOARD count=%zu shown=%zu", count, shown);
    if (count > 0) {
        ScoreRow *rows = malloc(count * sizeof(ScoreRow));
        if (rows == NULL) {
            free(records);
            return;
        }
        for (size_t index = 0; index < count; ++index) {
            rows[index].profile = records[index];
            rows[index].score = dom_metric(&records[index], request->metric);
        }
        qsort(rows, count, sizeof(ScoreRow), srch_score_compare);
        for (size_t index = 0; index < shown; ++index) {
            met_add(out, "RANK %zu id=%s score=%" PRId64, index + 1,
                    rows[index].profile.id, rows[index].score);
        }
        free(rows);
    }
    free(records);
}
