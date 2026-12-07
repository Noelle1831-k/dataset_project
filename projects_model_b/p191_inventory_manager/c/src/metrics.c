#include "common.h"

static int compare_values(const void *left_ptr, const void *right_ptr) {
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

int64_t met_service_score(const DomItem *item) {
    if (item->received <= 0) {
        return 0;
    }
    return item->sold * INT64_C(10000) / item->received;
}

int64_t met_median(const int64_t *values, size_t count) {
    int64_t *copy;
    int64_t answer;
    if (count == 0) {
        return 0;
    }
    copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), compare_values);
    answer = copy[(count - 1) / 2];
    free(copy);
    return answer;
}

int64_t met_percentile(const int64_t *values, size_t count, int pct) {
    int64_t *copy;
    int64_t answer;
    size_t index;
    if (count == 0) {
        return 0;
    }
    copy = (int64_t *)malloc(count * sizeof(int64_t));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, count * sizeof(int64_t));
    qsort(copy, count, sizeof(int64_t), compare_values);
    index = (count - 1) * (size_t)pct / 100;
    answer = copy[index];
    free(copy);
    return answer;
}

StatusCode met_evaluate(const Registry *registry, const EngineState *state,
                        Summary *summary) {
    size_t count = reg_count(registry);
    int64_t *stocks = NULL;
    size_t index;
    memset(summary, 0, sizeof(*summary));
    if (count > 0) {
        stocks = (int64_t *)malloc(count * sizeof(int64_t));
        if (stocks == NULL) {
            return ST_STATE;
        }
    }
    for (index = 0; index < count; ++index) {
        const DomItem *item = reg_at(registry, index);
        stocks[index] = item->stock;
        summary->units += item->stock;
        summary->value += dom_value(item);
    }
    summary->skus = (int64_t)count;
    summary->cash = state->cash;
    summary->revenue = state->revenue;
    summary->cogs = state->cogs;
    summary->profit = state->revenue - state->cogs;
    summary->demand = state->demand;
    summary->filled = state->filled;
    summary->stockouts = state->stockouts;
    summary->fill_bps = state->demand > 0
        ? state->filled * INT64_C(10000) / state->demand : 0;
    summary->turnover_bps = summary->value > 0
        ? state->cogs * INT64_C(10000) / summary->value : 0;
    summary->avg_stock = count > 0 ? summary->units / (int64_t)count : 0;
    summary->median_stock = met_median(stocks, count);
    summary->p90_stock = met_percentile(stocks, count, 90);
    summary->low = reg_low_count(registry);
    summary->out = reg_out_count(registry);
    free(stocks);
    return ST_OK;
}

void met_report_line(const Summary *summary, char *buffer, size_t size) {
    snprintf(buffer, size,
             "REPORT skus=%" PRId64 " units=%" PRId64 " value=%" PRId64
             " cash=%" PRId64 " revenue=%" PRId64 " cogs=%" PRId64
             " profit=%" PRId64 " demand=%" PRId64 " filled=%" PRId64
             " stockouts=%" PRId64 " fill_bps=%" PRId64
             " turnover_bps=%" PRId64 " avg_stock=%" PRId64
             " median_stock=%" PRId64 " p90_stock=%" PRId64
             " low=%" PRId64 " out=%" PRId64,
             summary->skus, summary->units, summary->value, summary->cash,
             summary->revenue, summary->cogs, summary->profit,
             summary->demand, summary->filled, summary->stockouts,
             summary->fill_bps, summary->turnover_bps, summary->avg_stock,
             summary->median_stock, summary->p90_stock, summary->low,
             summary->out);
}
