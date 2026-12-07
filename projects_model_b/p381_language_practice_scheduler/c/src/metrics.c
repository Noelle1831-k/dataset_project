#include "common.h"

static int cmp_scores(const void *left, const void *right) {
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

StatusCode met_summarize(Registry *registry, const char *lang,
                         MetricBundle *bundle, Err *err) {
    int matched = 0;
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].lang, lang) == 0) {
            matched++;
        }
    }
    if (matched == 0) {
        err_set(err, "EMPTY");
        return ST_EMPTY;
    }
    int64_t *scores = (int64_t *)malloc(sizeof(int64_t) * (size_t)matched);
    if (scores == NULL) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    memset(bundle, 0, sizeof(*bundle));
    bundle->count = (int64_t)matched;
    bundle->best = 0;
    int slot = 0;
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        Session *session = &registry->items[index];
        if (strcmp(session->lang, lang) != 0) {
            continue;
        }
        bundle->planned += session->minutes;
        bundle->actual += session->actual;
        if (strcmp(session->status, "completed") == 0) {
            bundle->completed++;
        }
        scores[slot] = session->score;
        slot++;
        total += session->score;
        if (session->score > bundle->best) {
            bundle->best = session->score;
        }
    }
    bundle->mean = total / bundle->count;
    qsort(scores, (size_t)matched, sizeof(int64_t), cmp_scores);
    bundle->median = scores[(matched - 1) / 2];
    bundle->p90 = scores[((matched - 1) * 90) / 100];
    free(scores);
    return ST_OK;
}

StatusCode met_report(Registry *registry, const char *lang, Err *err) {
    MetricBundle bundle;
    StatusCode rc = met_summarize(registry, lang, &bundle, err);
    if (rc != ST_OK) {
        return rc;
    }
    printf("LANG %s COUNT %" PRId64 "\n", lang, bundle.count);
    printf("MINUTES planned=%" PRId64 " actual=%" PRId64 "\n",
           bundle.planned, bundle.actual);
    printf("SCORE mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " best=%" PRId64 "\n",
           bundle.mean, bundle.median, bundle.p90, bundle.best);
    printf("STATUS completed=%" PRId64 " planned=%" PRId64 "\n",
           bundle.completed, bundle.count - bundle.completed);
    return ST_OK;
}
