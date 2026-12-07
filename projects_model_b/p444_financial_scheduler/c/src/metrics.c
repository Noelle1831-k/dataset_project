#include "common.h"
#include <stdarg.h>

void out_reset(LineBuf *out)
{
    out->count = 0;
}

void out_add(LineBuf *out, const char *format, ...)
{
    va_list args;
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(out->lines[out->count], OUT_LINE_MAX, format, args);
    va_end(args);
    out->count += 1;
}

StatusCode met_parse_report(const Pairs *pairs, int64_t *month, int64_t *horizon,
                            int64_t *budget)
{
    static const char *const keys[] = {"month", "horizon", "budget"};
    StatusCode code;
    int index;
    for (index = 0; index < pairs->count; index += 1) {
        int probe;
        bool known = false;
        for (probe = 0; probe < 3; probe += 1) {
            if (strcmp(pairs->items[index].key, keys[probe]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    if (pairs_missing(pairs, keys, 3)) {
        return ST_BAD_ARG;
    }
    code = lex_decode_int(pairs_get(pairs, "month"), month);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_int(pairs_get(pairs, "horizon"), horizon);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_int(pairs_get(pairs, "budget"), budget);
    if (code != ST_OK) {
        return code;
    }
    if (*month < 1 || *month > 12) {
        return ST_RANGE;
    }
    if (*horizon < 1 || *horizon > 31) {
        return ST_RANGE;
    }
    if (*budget < 0 || *budget > MET_BUDGET_MAX) {
        return ST_RANGE;
    }
    return ST_OK;
}

static int64_t total_of(const Entry *entries, int count, const char *kind)
{
    int64_t total = 0;
    int index;
    for (index = 0; index < count; index += 1) {
        if (strcmp(entries[index].kind, kind) == 0) {
            total += entries[index].amount;
        }
    }
    return total;
}

static int64_t find_shortfall(const Entry *due, int count, int64_t horizon, int64_t budget)
{
    int64_t balance = budget;
    int64_t day;
    for (day = 1; day <= horizon; day += 1) {
        int index;
        for (index = 0; index < count; index += 1) {
            if (due[index].day == day && strcmp(due[index].kind, "income") == 0) {
                balance += due[index].amount;
            }
        }
        for (index = 0; index < count; index += 1) {
            if (due[index].day == day && strcmp(due[index].kind, "expense") == 0) {
                balance -= due[index].amount;
                if (balance < 0) {
                    return day;
                }
            }
        }
    }
    return 0;
}

ReportResult met_project(const Registry *registry, int64_t month, int64_t horizon,
                         int64_t budget)
{
    Entry due[REG_MAX_ENTRIES];
    ReportResult result;
    int count = 0;
    int index;
    for (index = 0; index < registry->count; index += 1) {
        const Entry *entry = &registry->items[index];
        if (strcmp(entry->status, "active") != 0) {
            continue;
        }
        if (!dom_in_month_scope(entry, (int)month)) {
            continue;
        }
        if (entry->day <= horizon) {
            due[count] = *entry;
            count += 1;
        }
    }
    result.income = total_of(due, count, "income");
    result.expense = total_of(due, count, "expense");
    result.net = result.income - result.expense;
    if (result.income > 0) {
        result.ratio = result.expense * 10000 / result.income;
    } else {
        result.ratio = result.expense > 0 ? 10000 : 0;
    }
    result.count = count;
    result.shortfall = find_shortfall(due, count, horizon, budget);
    if (result.shortfall > 0) {
        snprintf(result.alert, sizeof(result.alert), "CRITICAL");
    } else if (result.ratio >= MET_RATIO_TIGHT) {
        snprintf(result.alert, sizeof(result.alert), "TIGHT");
    } else {
        snprintf(result.alert, sizeof(result.alert), "SAFE");
    }
    return result;
}

void met_render_report(const ReportResult *result, LineBuf *out)
{
    out_add(out, "INCOME %" PRId64, result->income);
    out_add(out, "EXPENSE %" PRId64, result->expense);
    out_add(out, "NET %" PRId64, result->net);
    out_add(out, "RATIO %" PRId64, result->ratio);
    out_add(out, "COUNT %" PRId64, result->count);
    out_add(out, "SHORTFALL %" PRId64, result->shortfall);
    out_add(out, "ALERT %s", result->alert);
}
