#include "app.h"

static void fill_route(Route *route, const char *rid, const char *mode,
                       const char *src, const char *dst, long long dist,
                       long long dur, long long cost, int seq) {
    memset(route, 0, sizeof(Route));
    snprintf(route->rid, sizeof(route->rid), "%s", rid);
    snprintf(route->mode, sizeof(route->mode), "%s", mode);
    snprintf(route->src, sizeof(route->src), "%s", src);
    snprintf(route->dst, sizeof(route->dst), "%s", dst);
    route->dist = dist;
    route->dur = dur;
    route->cost = cost;
    route->seq = seq;
}

void add_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
               char *out, int cap) {
    const char *rid;
    const char *mode;
    char src[MAX_CODE_LEN + 1];
    char dst[MAX_CODE_LEN + 1];
    long long dist = 0;
    long long dur = 0;
    long long cost = 0;
    int s1;
    int s2;
    int s3;
    Route route;
    Record record;
    if (argc != 7) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    rid = tokens[0];
    mode = parse_mode(tokens[1]);
    upper_copy(tokens[2], src, MAX_CODE_LEN + 1);
    upper_copy(tokens[3], dst, MAX_CODE_LEN + 1);
    if (!is_ident(rid) || !is_code(src) || !is_code(dst)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (strcmp(src, dst) == 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (mode == NULL) {
        snprintf(out, (size_t)cap, "ERR MODE");
        return;
    }
    s1 = parse_bounded(tokens[4], 1, 100000, &dist);
    s2 = parse_bounded(tokens[5], 1, 100000, &dur);
    s3 = parse_bounded(tokens[6], 0, 1000000, &cost);
    if (s1 == 1 || s2 == 1 || s3 == 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (s1 == 2 || s2 == 2 || s3 == 2) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    if (store_get(state, rid) != NULL) {
        snprintf(out, (size_t)cap, "ERR DUP");
        return;
    }
    fill_route(&route, rid, mode, src, dst, dist, dur, cost, store_next_stamp(state));
    if (store_put(state, &route) != 0) {
        snprintf(out, (size_t)cap, "ERR CAP");
        return;
    }
    memset(&record, 0, sizeof(Record));
    snprintf(record.kind, sizeof(record.kind), "ADD");
    snprintf(record.rid, sizeof(record.rid), "%s", rid);
    history_push(&state->history, &record);
    snprintf(out, (size_t)cap, "OK ADD %s", rid);
}

void update_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                  char *out, int cap) {
    const char *rid;
    Route *route;
    long long dist = 0;
    long long dur = 0;
    long long cost = 0;
    int s1;
    int s2;
    int s3;
    Record record;
    if (argc != 4) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    rid = tokens[0];
    if (!is_ident(rid)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    s1 = parse_bounded(tokens[1], 1, 100000, &dist);
    s2 = parse_bounded(tokens[2], 1, 100000, &dur);
    s3 = parse_bounded(tokens[3], 0, 1000000, &cost);
    if (s1 == 1 || s2 == 1 || s3 == 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (s1 == 2 || s2 == 2 || s3 == 2) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    route = store_get(state, rid);
    if (route == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    memset(&record, 0, sizeof(Record));
    snprintf(record.kind, sizeof(record.kind), "UPD");
    snprintf(record.rid, sizeof(record.rid), "%s", rid);
    record.prev_dist = route->dist;
    record.prev_dur = route->dur;
    record.prev_cost = route->cost;
    history_push(&state->history, &record);
    route->dist = dist;
    route->dur = dur;
    route->cost = cost;
    snprintf(out, (size_t)cap, "OK UPD %s %lld %lld %lld", rid, dist, dur, cost);
}

void delete_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                  char *out, int cap) {
    const char *rid;
    Route *route;
    Record record;
    if (argc != 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    rid = tokens[0];
    if (!is_ident(rid)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    route = store_get(state, rid);
    if (route == NULL) {
        snprintf(out, (size_t)cap, "ERR NOENT");
        return;
    }
    memset(&record, 0, sizeof(Record));
    snprintf(record.kind, sizeof(record.kind), "DEL");
    snprintf(record.rid, sizeof(record.rid), "%s", rid);
    record.saved = *route;
    record.has_route = 1;
    history_push(&state->history, &record);
    store_drop(state, rid);
    snprintf(out, (size_t)cap, "OK DEL %s", rid);
}
