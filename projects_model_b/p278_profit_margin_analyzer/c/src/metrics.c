#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

int64_t met_mean_bps(const int64_t *values, size_t count) {
    int64_t total = 0;
    if (count == 0) {
        return 0;
    }
    for (size_t i = 0; i < count; ++i) {
        total += values[i];
    }
    return dom_trunc_div(total, (int64_t)count);
}

int64_t met_median_bps(const int64_t *values, size_t count) {
    int64_t data[MAX_ENTITIES];
    size_t middle;
    if (count == 0) {
        return 0;
    }
    memcpy(data, values, count * sizeof(int64_t));
    qsort(data, count, sizeof(int64_t), compare_i64);
    middle = count / 2;
    if (count % 2 == 1) {
        return data[middle];
    }
    return dom_trunc_div(data[middle - 1] + data[middle], 2);
}

int64_t met_percentile_bps(const int64_t *values, size_t count, int percentile) {
    int64_t data[MAX_ENTITIES];
    size_t index;
    if (count == 0) {
        return 0;
    }
    memcpy(data, values, count * sizeof(int64_t));
    qsort(data, count, sizeof(int64_t), compare_i64);
    index = ((count - 1) * (size_t)percentile) / 100;
    return data[index];
}

StatusCode met_report(Registry *registry, const ParsedLine *line) {
    const char *const allowed[] = {"id"};
    const char *id;
    int64_t revenue;
    int64_t cost;
    int64_t profit;
    int64_t weighted;
    int64_t margins[MAX_ENTITIES];
    char pct_text[64];
    Entity *best;
    Entity *worst;
    StatusCode status = lex_check_keys(line, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    id = lex_param(line, "id");
    if (id == NULL) {
        reg_totals(registry, &revenue, &cost);
        profit = revenue - cost;
        weighted = dom_margin_bps(revenue, cost);
        for (size_t i = 0; i < reg_count(registry); ++i) {
            margins[i] = dom_margin_bps(registry->items[i].revenue, registry->items[i].cost);
        }
        best = &registry->items[0];
        worst = &registry->items[0];
        for (size_t i = 1; i < reg_count(registry); ++i) {
            Entity *entity = &registry->items[i];
            int64_t bps = margins[i];
            int64_t best_bps = dom_margin_bps(best->revenue, best->cost);
            int64_t worst_bps = dom_margin_bps(worst->revenue, worst->cost);
            if (bps > best_bps || (bps == best_bps && strcmp(entity->id, best->id) < 0)) {
                best = entity;
            }
            if (bps < worst_bps || (bps == worst_bps && strcmp(entity->id, worst->id) < 0)) {
                worst = entity;
            }
        }
        dom_format_pct(weighted, pct_text, sizeof(pct_text));
        printf("REPORT count=%d revenue=%" PRId64 " cost=%" PRId64 " profit=%" PRId64
               " margin_bps=%" PRId64 " margin_pct=%s avg_margin_bps=%" PRId64
               " median_margin_bps=%" PRId64 " p90_margin_bps=%" PRId64
               " loss_count=%d best_id=%s worst_id=%s\n",
               (int)reg_count(registry), revenue, cost, profit, weighted, pct_text,
               met_mean_bps(margins, reg_count(registry)),
               met_median_bps(margins, reg_count(registry)),
               met_percentile_bps(margins, reg_count(registry), 90),
               (int)reg_loss_count(registry), best->id, worst->id);
        return ST_OK;
    }
    if (!dom_valid_id(id)) {
        return ST_BAD_ARG;
    }
    Entity *entity = reg_find(registry, id);
    if (entity == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t bps = dom_margin_bps(entity->revenue, entity->cost);
    profit = dom_profit(entity);
    dom_format_pct(bps, pct_text, sizeof(pct_text));
    printf("REPORT id=%s revenue=%" PRId64 " cost=%" PRId64 " profit=%" PRId64
           " margin_bps=%" PRId64 " margin_pct=%s grade=%s alert=%s\n",
           entity->id, entity->revenue, entity->cost, profit, bps, pct_text,
           dom_grade(profit, bps), dom_alert(profit, bps));
    return ST_OK;
}
