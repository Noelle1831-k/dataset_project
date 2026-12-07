#include "common.h"

typedef struct {
    const Plan *plan;
    int64_t value;
} Candidate;

static bool candidate_before(const Candidate *left, const Candidate *right, bool descending) {
    if (left->value != right->value) {
        return descending ? left->value > right->value : left->value < right->value;
    }
    return strcmp(left->plan->id, right->plan->id) < 0;
}

StatusCode srch_rank(const Registry *registry, const ParsedLine *parsed, LineBuffer *out) {
    static const char *const metrics[] = {"remaining", "expenses", "savings", "utilization"};
    static const char *const orders[] = {"asc", "desc"};
    char metric[16];
    char order[8] = "desc";
    int64_t limit_value = 5;
    int64_t minimum = 0;
    int64_t maximum = 0;
    StatusCode status = lex_enum(parsed, "metric", metrics, 4, metric, sizeof(metric));
    if (status == ST_OK) status = lex_int_default(parsed, "limit", 1, 100, 5, &limit_value);
    if (status == ST_OK && lex_value(parsed, "order") != NULL) {
        status = lex_enum(parsed, "order", orders, 2, order, sizeof(order));
    }
    if (status == ST_OK && lex_value(parsed, "min") != NULL) {
        status = lex_int(parsed, "min", -MAX_MONEY, MAX_MONEY, &minimum);
    }
    if (status == ST_OK && lex_value(parsed, "max") != NULL) {
        status = lex_int(parsed, "max", -MAX_MONEY, MAX_MONEY, &maximum);
    }
    if (status != ST_OK) return status;
    bool has_minimum = lex_value(parsed, "min") != NULL;
    bool has_maximum = lex_value(parsed, "max") != NULL;
    if (has_minimum && has_maximum && minimum > maximum) return ST_BAD_ARG;

    Candidate *candidates = NULL;
    size_t count = 0;
    if (registry->count > 0) {
        candidates = malloc(registry->count * sizeof(Candidate));
        if (candidates == NULL) exit(1);
    }
    bool descending = strcmp(order, "desc") == 0;
    for (size_t index = 0; index < registry->count; index++) {
        const Plan *plan = &registry->plans[index];
        int64_t value = met_metric(plan, metric);
        if (has_minimum && value < minimum) continue;
        if (has_maximum && value > maximum) continue;
        candidates[count].plan = plan;
        candidates[count].value = value;
        count++;
    }
    for (size_t index = 1; index < count; index++) {
        Candidate item = candidates[index];
        size_t position = index;
        while (position > 0 && candidate_before(&item, &candidates[position - 1], descending)) {
            candidates[position] = candidates[position - 1];
            position--;
        }
        candidates[position] = item;
    }
    size_t emitted = (size_t)limit_value < count ? (size_t)limit_value : count;
    status = lb_push(out, "RANK count=%zu metric=%s limit=%" PRId64, emitted, metric, limit_value);
    if (status == ST_OK) {
        for (size_t index = 0; index < emitted; index++) {
            status = lb_push(out, "RANK rank=%zu id=%s metric=%s value=%" PRId64,
                             index + 1, candidates[index].plan->id, metric,
                             candidates[index].value);
            if (status != ST_OK) break;
        }
    }
    free(candidates);
    return status;
}
