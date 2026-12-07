#include "app.h"

static void query_reject(Buffer *out, const char *code) {
    buf_line(out, "%s", code);
}

void show_flow(Store *store, const Tokens *tokens, Buffer *out) {
    if (tokens->count != 2) {
        query_reject(out, "ERR ARGS");
        return;
    }
    long long id_value = 0;
    if (!parse_bounded(tokens, 1, 1, MAX_ID, &id_value)) {
        char code[24];
        classify_error(tokens, 1, 1, MAX_ID, code, sizeof(code));
        if (code[0] == '\0') {
            snprintf(code, sizeof(code), "ERR RANGE");
        }
        query_reject(out, code);
        return;
    }
    Flow *flow = store_get(store, (int)id_value);
    if (flow == NULL) {
        query_reject(out, "ERR NOENT");
        return;
    }
    int score = risk_score(flow);
    char band[16];
    risk_band(score, band, sizeof(band));
    buf_line(out, "FLOW %d %s %s %d %lld %d %d %s", flow->id, flow->src, flow->dst, flow->port, flow->bytes,
             flow->flags, score, band);
}

void filter_flows(Store *store, const Tokens *tokens, Buffer *out) {
    if (tokens->count != 3) {
        query_reject(out, "ERR ARGS");
        return;
    }
    long long port = -1;
    if (strcmp(tokens->items[1], "ALL") != 0) {
        if (!parse_bounded(tokens, 1, 1, MAX_PORT, &port)) {
            char code[24];
            classify_error(tokens, 1, 1, MAX_PORT, code, sizeof(code));
            if (code[0] == '\0') {
                snprintf(code, sizeof(code), "ERR RANGE");
            }
            query_reject(out, code);
            return;
        }
    }
    long long min_bytes = 0;
    if (!parse_bounded(tokens, 2, 0, MAX_BYTES, &min_bytes)) {
        char code[24];
        classify_error(tokens, 2, 0, MAX_BYTES, code, sizeof(code));
        if (code[0] == '\0') {
            snprintf(code, sizeof(code), "ERR RANGE");
        }
        query_reject(out, code);
        return;
    }
    int matched = 0;
    int index = 0;
    while (index < store->len) {
        Flow *flow = &store->items[index];
        index += 1;
        if (flow->bytes < min_bytes) {
            continue;
        }
        if (port >= 0 && (long long)flow->port != port) {
            continue;
        }
        matched += 1;
    }
    buf_line(out, "Q %d", matched);
    index = 0;
    while (index < store->len) {
        Flow *flow = &store->items[index];
        index += 1;
        if (flow->bytes < min_bytes) {
            continue;
        }
        if (port >= 0 && (long long)flow->port != port) {
            continue;
        }
        buf_line(out, "ROW %d %s %d %lld %d", flow->id, flow->src, flow->port, flow->bytes, risk_score(flow));
    }
}
