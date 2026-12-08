#include "common.h"

#include <stdarg.h>

void res_init(Result *result) {
    result->status = ST_OK;
    result->nlines = 0;
}

void res_push(Result *result, const char *format, ...) {
    if (result->nlines >= MAX_OUT) {
        return;
    }
    char *slot = result->lines[result->nlines];
    va_list args;
    va_start(args, format);
    vsnprintf(slot, MAX_LINE, format, args);
    va_end(args);
    result->nlines += 1;
}

int64_t met_weighted_yield(const Client *client) {
    if (client->budget == 0) {
        return 0;
    }
    return dom_gain(client) * 10000 / client->budget;
}

void met_stats(Client **clients, int count, ScoreStats *stats) {
    stats->count = count;
    stats->mean = 0;
    stats->median = 0;
    stats->top = 0;
    if (count <= 0) {
        return;
    }
    int64_t values[MAX_CLIENTS];
    for (int i = 0; i < count; i += 1) {
        values[i] = dom_score(clients[i]);
    }
    for (int i = 1; i < count; i += 1) {
        int64_t key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    stats->mean = total / count;
    stats->median = values[(count - 1) / 2];
    stats->top = values[count - 1];
}

void met_client_line(const Client *client, char *buffer, size_t size) {
    const char *risk = client->risk == RISK_LOW ? "low" :
                       client->risk == RISK_MID ? "mid" : "high";
    snprintf(buffer, size, "CLIENT %s %s %" PRId64 " %" PRId64,
             client->cid, risk, client->budget, dom_score(client));
}

void met_report(const Client *client, Result *result) {
    const char *risk = client->risk == RISK_LOW ? "low" :
                       client->risk == RISK_MID ? "mid" : "high";
    int64_t invested = dom_invested(client);
    res_push(result, "REPORT client=%s", client->cid);
    res_push(result, "NAME %s", client->name);
    res_push(result, "BUDGET %" PRId64, client->budget);
    res_push(result, "INVESTED %" PRId64, invested);
    res_push(result, "FREE %" PRId64, client->budget - invested);
    res_push(result, "RISK %s", risk);
    res_push(result, "GAIN %" PRId64, dom_gain(client));
    res_push(result, "YIELD_BPS %" PRId64, met_weighted_yield(client));
    res_push(result, "SCORE %" PRId64, dom_score(client));
    for (int i = 0; i < 4; i += 1) {
        if (client->alloc[i] > 0) {
            res_push(result, "ALLOC %s %" PRId64 " %" PRId64 " %" PRId64,
                     PRODUCT_CODES[i], client->alloc[i], PRODUCT_BPS[i],
                     client->alloc[i] * PRODUCT_BPS[i] / 10000);
        }
    }
    res_push(result, "END");
}

void met_stats_line(const ScoreStats *stats, char *buffer, size_t size) {
    snprintf(buffer, size, "STATS count=%d mean=%" PRId64 " median=%" PRId64
             " top=%" PRId64, stats->count, stats->mean, stats->median, stats->top);
}

const char *met_status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_PRODUCT: return "PRODUCT";
        case ST_POLICY: return "POLICY";
        case ST_BUDGET: return "BUDGET";
        case ST_SYNTAX: return "SYNTAX";
        default: return "OK";
    }
}
