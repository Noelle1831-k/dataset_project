#include "common.h"

void met_print_track(FILE *out, const Track *track) {
    fprintf(out, "%s lang=%s cues=%" PRId64 " offset=%" PRId64
            " conf=%" PRId64 " score=%" PRId64 " status=%s\n",
            track->id, track->lang, track->cues, track->offset,
            track->confidence, dom_score(track), dom_status(track));
}

static int score_order(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Result met_report(const Registry *registry, const Journal *journal, FILE *out) {
    int count = reg_count(registry);
    int64_t *scores = NULL;
    if (count > 0) {
        scores = malloc((size_t)count * sizeof(int64_t));
        if (scores == NULL) {
            return res_error(ST_BAD_ARG, "INTERNAL");
        }
    }
    int64_t total = 0;
    for (int index = 0; index < count; index += 1) {
        scores[index] = dom_score(reg_at(registry, index));
        total += scores[index];
    }
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t minimum = 0;
    int64_t maximum = 0;
    if (count > 0) {
        mean = total / (int64_t)count;
        qsort(scores, (size_t)count, sizeof(int64_t), score_order);
        int middle = count / 2;
        if (count % 2 == 1) {
            median = scores[middle];
        } else {
            median = (scores[middle - 1] + scores[middle]) / 2;
        }
        int p90_index = ((count - 1) * 90) / 100;
        p90 = scores[p90_index];
        minimum = scores[0];
        maximum = scores[count - 1];
    }
    fprintf(out, "REPORT tracks=%d mean_score=%" PRId64 " median_score=%" PRId64
            " p90_score=%" PRId64 " min_score=%" PRId64 " max_score=%" PRId64
            " created=%" PRId64 " removed=%" PRId64 " history=%d\n",
            count, mean, median, p90, minimum, maximum,
            registry->created, registry->removed, jrn_depth(journal));
    free(scores);
    return res_ok();
}
