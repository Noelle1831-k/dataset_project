#include "common.h"

static const char *FCT_ALLOWED[] = {"id", "horizon", NULL};
static const char *FCT_REQUIRED[] = {"id", "horizon", NULL};

int64_t met_trunc_div(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

int64_t met_mean(const Series *series) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < series->n; ++index) {
        total += series->values[index];
    }
    return met_trunc_div(total, (int64_t)series->n);
}

int64_t met_median(const Series *series) {
    int64_t ordered[MAX_POINTS];
    size_t index;
    if (series->n == 0) {
        return 0;
    }
    for (index = 0; index < series->n; ++index) {
        ordered[index] = series->values[index];
    }
    for (index = 1; index < series->n; ++index) {
        const int64_t key = ordered[index];
        size_t position = index;
        while (position > 0 && ordered[position - 1] > key) {
            ordered[position] = ordered[position - 1];
            position -= 1;
        }
        ordered[position] = key;
    }
    if (series->n % 2 == 1) {
        return ordered[series->n / 2];
    }
    return met_trunc_div(ordered[series->n / 2 - 1] + ordered[series->n / 2], 2);
}

int64_t met_latest(const Series *series) {
    return series->n == 0 ? 0 : series->values[series->n - 1];
}

int64_t met_trend(const Series *series) {
    int64_t delta = 0;
    size_t index;
    if (series->n < 2) {
        return 0;
    }
    for (index = 1; index < series->n; ++index) {
        delta += series->values[index] - series->values[index - 1];
    }
    return met_trunc_div(delta, (int64_t)(series->n - 1));
}

void met_write_row(Output *out, const Series *series) {
    dom_out_add(out, "ROW id=%s mean=%lld median=%lld latest=%lld n=%d trend=%lld",
                series->id, (long long)met_mean(series),
                (long long)met_median(series), (long long)met_latest(series),
                (int)series->n, (long long)met_trend(series));
}

StatusCode met_forecast(const Registry *registry, const ParsedLine *line,
                        Output *out) {
    StatusCode status = lex_require(line, FCT_ALLOWED, FCT_REQUIRED);
    const char *id;
    const Series *series;
    int horizon = 0;
    int64_t slope;
    int64_t base;
    int step;
    if (status != ST_OK) {
        return status;
    }
    id = lex_get(line, "id");
    if (!dom_valid_id(id)) {
        return ST_BAD_ID;
    }
    series = reg_find_const(registry, id);
    if (series == NULL) {
        return ST_NOT_FOUND;
    }
    if (series->n < 2) {
        return ST_EMPTY;
    }
    status = lex_horizon(lex_get(line, "horizon"), &horizon);
    if (status != ST_OK) {
        return status;
    }
    slope = met_trend(series);
    base = series->values[series->n - 1];
    dom_out_add(out, "FORECAST id=%s slope=%lld base=%lld horizon=%d", id,
                (long long)slope, (long long)base, horizon);
    for (step = 1; step <= horizon; ++step) {
        dom_out_add(out, "PREDICT step=%d value=%lld", step,
                    (long long)(base + slope * step));
    }
    return ST_OK;
}
