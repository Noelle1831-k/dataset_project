#include "app.h"

static int ensure_anomaly_capacity(State *state) {
    if (state->anomaly_count < state->anomaly_cap) {
        return 1;
    }
    int cap = state->anomaly_cap == 0 ? 8 : state->anomaly_cap * 2;
    Anomaly *grown = realloc(state->anomalies, sizeof(Anomaly) * (size_t)cap);
    if (grown == NULL) {
        return 0;
    }
    state->anomalies = grown;
    state->anomaly_cap = cap;
    return 1;
}

void create_series(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 4) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int ok_window = 0;
    int ok_threshold = 0;
    long long window = parse_int(tokens->items[2], &ok_window);
    long long threshold = parse_int(tokens->items[3], &ok_threshold);
    if (!valid_id(tokens->items[1]) || !ok_window || !ok_threshold) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (window < 2 || window > 50 || threshold < 0 || threshold > 100000) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    int index = find_series(state, tokens->items[1]);
    if (index >= 0) {
        take_snapshot(state);
        state->series[index].window = (int)window;
        state->series[index].threshold_bp = threshold;
    } else {
        if (state->series_count >= MAX_SERIES) {
            snprintf(out, (size_t)cap, "ERR FULL");
            return;
        }
        take_snapshot(state);
        Series *series = &state->series[state->series_count];
        memset(series, 0, sizeof(Series));
        snprintf(series->id, sizeof(series->id), "%s", tokens->items[1]);
        series->window = (int)window;
        series->threshold_bp = threshold;
        state->series_count += 1;
    }
    snprintf(out, (size_t)cap, "OK SERIES %s", tokens->items[1]);
}

void delete_series(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int index = find_series(state, tokens->items[1]);
    if (index < 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    take_snapshot(state);
    free(state->series[index].points);
    for (int i = index + 1; i < state->series_count; i += 1) {
        state->series[i - 1] = state->series[i];
    }
    state->series_count -= 1;
    int write = 0;
    for (int i = 0; i < state->anomaly_count; i += 1) {
        if (strcmp(state->anomalies[i].sid, tokens->items[1]) != 0) {
            if (write != i) {
                state->anomalies[write] = state->anomalies[i];
            }
            write += 1;
        }
    }
    state->anomaly_count = write;
    snprintf(out, (size_t)cap, "OK DELETE %s", tokens->items[1]);
}

void observe(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 4) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int ok_ts = 0;
    int ok_value = 0;
    long long timestamp = parse_int(tokens->items[2], &ok_ts);
    long long value = parse_int(tokens->items[3], &ok_value);
    if (!ok_ts || !ok_value) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (timestamp < 0 || timestamp > 1000000000LL || llabs(value) > 1000000LL) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    int index = find_series(state, tokens->items[1]);
    if (index < 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    Series *series = &state->series[index];
    int point_index = find_point(series, timestamp);
    if (point_index < 0 && series->point_count >= MAX_POINTS) {
        snprintf(out, (size_t)cap, "ERR FULL");
        return;
    }
    take_snapshot(state);
    if (point_index >= 0) {
        series->points[point_index].value = value;
    } else {
        Point point;
        point.ts = timestamp;
        point.value = value;
        insert_point(series, point);
    }
    snprintf(out, (size_t)cap, "OK OBSERVE %s %lld", tokens->items[1], timestamp);
}

void analyze(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int index = find_series(state, tokens->items[1]);
    if (index < 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    Series *series = &state->series[index];
    if (series->point_count < 2) {
        snprintf(out, (size_t)cap, "ERR STATE");
        return;
    }
    int count = series->window < series->point_count ? series->window : series->point_count;
    int start = series->point_count - count;
    long long total = 0;
    for (int i = start; i < series->point_count; i += 1) {
        total += series->points[i].value;
    }
    long long mean = trunc_div(total, (long long)count);
    long long mad = 0;
    for (int i = start; i < series->point_count; i += 1) {
        mad += llabs(series->points[i].value - mean);
    }
    mad /= (long long)count;
    Point latest = series->points[series->point_count - 1];
    long long deviation = llabs(latest.value - mean);
    int existing = find_anomaly_at(state, tokens->items[1], latest.ts);
    if (existing >= 0) {
        Anomaly *item = &state->anomalies[existing];
        snprintf(out, (size_t)cap, "ANOMALY %s %s %lld %lld %lld",
                 item->aid, tokens->items[1], latest.ts, latest.value, item->score);
        return;
    }
    int anomalous = (mad == 0 && deviation > 0) ||
        (mad > 0 && deviation * 10000 > series->threshold_bp * mad);
    if (!anomalous) {
        snprintf(out, (size_t)cap, "OK ANALYZE %s normal", tokens->items[1]);
        return;
    }
    take_snapshot(state);
    if (!ensure_anomaly_capacity(state)) {
        snprintf(out, (size_t)cap, "ERR FULL");
        return;
    }
    long long score = deviation * 10000;
    if (mad > 0) {
        score /= mad;
    }
    Anomaly *item = &state->anomalies[state->anomaly_count];
    snprintf(item->aid, sizeof(item->aid), "A%lld", state->next_anomaly);
    snprintf(item->sid, sizeof(item->sid), "%s", tokens->items[1]);
    item->ts = latest.ts;
    item->value = latest.value;
    item->score = score;
    item->acked = 0;
    state->next_anomaly += 1;
    state->anomaly_count += 1;
    snprintf(out, (size_t)cap, "ANOMALY %s %s %lld %lld %lld",
             item->aid, item->sid, item->ts, item->value, item->score);
}

void acknowledge(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int index = find_anomaly(state, tokens->items[1]);
    if (index < 0) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    if (state->anomalies[index].acked) {
        snprintf(out, (size_t)cap, "ERR EXISTS");
        return;
    }
    take_snapshot(state);
    state->anomalies[index].acked = 1;
    snprintf(out, (size_t)cap, "OK ACK %s", state->anomalies[index].aid);
}
