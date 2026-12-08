#include "common.h"

size_t met_rank_index(size_t count, size_t numerator, size_t denominator)
{
    size_t index;
    if (count == 0 || denominator == 0) {
        return 0;
    }
    index = (numerator * count + denominator - 1) / denominator - 1;
    return index;
}

static void met_sort_values(int64_t *values, size_t count)
{
    for (size_t index = 1; index < count; index++) {
        int64_t moving = values[index];
        size_t cursor = index;
        while (cursor > 0 && values[cursor - 1] > moving) {
            values[cursor] = values[cursor - 1];
            cursor--;
        }
        values[cursor] = moving;
    }
}

void met_compute(const Registry *reg, Stats *out)
{
    int64_t values[MAX_ACTIONS];
    size_t count = 0;
    memset(out, 0, sizeof(*out));
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].status == ACT_OK) {
            values[count++] = reg->items[index].amount;
        }
    }
    if (count == 0) {
        return;
    }
    met_sort_values(values, count);
    out->count = (int64_t)count;
    out->max = values[count - 1];
    out->min = values[0];
    for (size_t index = 0; index < count; index++) {
        out->sum += values[index];
    }
    out->mean = out->sum / (int64_t)count;
    size_t middle = count / 2;
    if (count % 2 == 1) {
        out->median = values[middle];
    } else {
        out->median = (values[middle - 1] + values[middle]) / 2;
    }
    out->p90 = values[met_rank_index(count, 9, 10)];
    for (size_t index = 0; index < count; index++) {
        if (values[index] > 2 * out->median) {
            out->outliers++;
        }
    }
}

const char *status_code(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_NOT_INIT:
        return "NOT_INIT";
    case ST_ALREADY_INIT:
        return "ALREADY_INIT";
    case ST_BANKRUPT:
        return "BANKRUPT";
    case ST_UNKNOWN_KIND:
        return "UNKNOWN_KIND";
    default:
        return "RANGE";
    }
}

void fmt_err(char *buf, size_t cap, StatusCode code)
{
    snprintf(buf, cap, "ERR %s", status_code(code));
}

void fmt_init(char *buf, size_t cap, const Company *company)
{
    snprintf(buf, cap, "OK cash=%" PRId64 " revenue=%" PRId64
             " opex=%" PRId64 " turn=%" PRId64,
             company->cash, company->revenue, company->opex, company->turn);
}

void fmt_act(char *buf, size_t cap, const Engine *engine)
{
    snprintf(buf, cap, "OK action=%" PRId64 " turn=%" PRId64
             " cash=%" PRId64 " score=%" PRId64,
             engine->last_action_id, engine->company.turn,
             engine->company.cash, dom_score(&engine->company));
}

void fmt_step(char *buf, size_t cap, const Company *company)
{
    snprintf(buf, cap, "OK turn=%" PRId64 " cash=%" PRId64
             " revenue=%" PRId64 " opex=%" PRId64 " profit=%" PRId64,
             company->turn, company->cash, dom_revenue_rate(company),
             company->opex, dom_profit_rate(company));
}

void fmt_undo(char *buf, size_t cap, const Engine *engine)
{
    snprintf(buf, cap, "OK reverted=%" PRId64 " turn=%" PRId64
             " cash=%" PRId64 " actions=%" PRId64,
             engine->last_reverted, engine->company.turn, engine->company.cash,
             (int64_t)reg_active_count(&engine->registry));
}

void fmt_stats(char *buf, size_t cap, const Stats *stats)
{
    snprintf(buf, cap, "STATS count=%" PRId64 " sum=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " max=%" PRId64 " min=%" PRId64 " outliers=%" PRId64,
             stats->count, stats->sum, stats->mean, stats->median, stats->p90,
             stats->max, stats->min, stats->outliers);
}

void fmt_report(char *buf, size_t cap, const Engine *engine)
{
    const Company *company = &engine->company;
    snprintf(buf, cap, "REPORT score=%" PRId64 " profit=%" PRId64
             " margin_bp=%" PRId64 " verdict=%s\n",
             dom_score(company), dom_profit_rate(company),
             dom_margin_bp(company), dom_verdict(company));
    size_t used = strlen(buf);
    snprintf(buf + used, cap - used, "STATE cash=%" PRId64 " revenue=%" PRId64
             " opex=%" PRId64 " price_bp=%" PRId64 " staff=%" PRId64
             " market_bp=%" PRId64 " turn=%" PRId64 " actions=%" PRId64
             " status=%s\n",
             company->cash, company->revenue, company->opex, company->price_bp,
             company->staff, company->market_bp, company->turn,
             (int64_t)reg_active_count(&engine->registry),
             dom_status_label(company));
    used = strlen(buf);
    snprintf(buf + used, cap - used, "ALERT count=%d flags=%s",
             engine->alert_count, engine->alert_count ? engine->alerts : "NONE");
}

int fmt_query(char *buf, size_t cap, const Action *rows[], size_t count)
{
    size_t used = 0;
    for (size_t index = 0; index < count; index++) {
        const Action *item = rows[index];
        if (used >= cap) {
            return 0;
        }
        int written = snprintf(buf + used, cap - used,
                               "ROW id=%" PRId64 " kind=%s amount=%" PRId64
                               " turn=%" PRId64 " status=%s\n",
                               item->id, dom_kind_name(item->kind), item->amount,
                               item->turn,
                               item->status == ACT_OK ? "OK" : "VOID");
        if (written < 0) {
            return 0;
        }
        used += (size_t)written;
    }
    if (used >= cap) {
        return 0;
    }
    snprintf(buf + used, cap - used, "END count=%" PRId64, (int64_t)count);
    return 1;
}
