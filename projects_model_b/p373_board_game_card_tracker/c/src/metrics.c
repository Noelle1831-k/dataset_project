#include "common.h"

static const char *MET_CONDS[5] = {"MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED"};

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Card *left = (const Card *)left_ptr;
    const Card *right = (const Card *)right_ptr;
    int64_t a = dom_score(left);
    int64_t b = dom_score(right);
    if (a != b) {
        return a > b ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode met_report(const Registry *registry, int64_t tick, Lines *lines) {
    Totals totals = reg_totals(registry);
    int64_t average = totals.cards > 0 ? totals.score / totals.cards : 0;
    char text[LINE_TEXT];
    snprintf(text, sizeof(text),
             "REPORT cards=%" PRId64 " units=%" PRId64 " value=%" PRId64
             " score=%" PRId64 " avg=%" PRId64 " tick=%" PRId64,
             totals.cards, totals.units, totals.value, totals.score, average, tick);
    if (!lines_add(lines, text)) return ST_STATE;
    ConditionCounts counts;
    reg_counts(registry, &counts);
    size_t used = (size_t)snprintf(text, sizeof(text), "CONDS");
    for (int index = 0; index < 5; index++) {
        int written = snprintf(text + used, sizeof(text) - used, " %s=%" PRId64,
                               MET_CONDS[index], counts.counts[index]);
        if (written < 0 || (size_t)written >= sizeof(text) - used) {
            return ST_STATE;
        }
        used += (size_t)written;
    }
    if (!lines_add(lines, text)) return ST_STATE;
    size_t count = 0;
    const Card *items = reg_items(registry, &count);
    Card *ranked = (Card *)malloc((count == 0 ? 1 : count) * sizeof(Card));
    if (ranked == NULL) return ST_STATE;
    for (size_t index = 0; index < count; index++) {
        ranked[index] = items[index];
    }
    qsort(ranked, count, sizeof(Card), compare_rank);
    size_t top = count < 3 ? count : 3;
    snprintf(text, sizeof(text), "LEADER count=%zu", top);
    if (!lines_add(lines, text)) {
        free(ranked);
        return ST_STATE;
    }
    for (size_t index = 0; index < top; index++) {
        snprintf(text, sizeof(text), "LEADER %zu id=%s score=%" PRId64,
                 index + 1, ranked[index].id, dom_score(&ranked[index]));
        if (!lines_add(lines, text)) {
            free(ranked);
            return ST_STATE;
        }
    }
    free(ranked);
    return ST_OK;
}
