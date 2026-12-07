#include "common.h"

void resp_reset(Response *response)
{
    response->count = 0;
    response->stop = false;
}

void resp_add(Response *response, const char *text)
{
    if (response->count >= MAX_OUTPUT_LINES) {
        return;
    }
    strncpy(response->lines[response->count], text, MAX_LINE_TEXT - 1);
    response->lines[response->count][MAX_LINE_TEXT - 1] = '\0';
    response->count++;
}

void resp_format(Response *response, const char *format, ...)
{
    char buffer[MAX_LINE_TEXT];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    resp_add(response, buffer);
}

void resp_err(Response *response, ErrCode code)
{
    resp_format(response, "ERR %s", lex_err_name(code));
}

void met_format_report(Response *response, const CategoryRow *rows, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        resp_format(response,
                    "REPORT category=%s spend=%" PRId64 " limit=%" PRId64
                    " remaining=%" PRId64 " status=%s",
                    rows[i].category, rows[i].spend, rows[i].limit,
                    rows[i].remaining, rows[i].status);
    }
}

void met_summary(Response *response, const CategoryRow *rows, int count)
{
    int64_t over = 0;
    int64_t under = 0;
    int64_t exact = 0;
    int64_t unbudgeted = 0;
    int64_t total_spend = 0;
    int64_t total_limit = 0;
    int i;
    for (i = 0; i < count; i++) {
        total_spend += rows[i].spend;
        if (rows[i].limit >= 0) {
            total_limit += rows[i].limit;
        }
        if (strcmp(rows[i].status, "OVER") == 0) {
            over++;
        } else if (strcmp(rows[i].status, "UNDER") == 0) {
            under++;
        } else if (strcmp(rows[i].status, "EXACT") == 0) {
            exact++;
        } else {
            unbudgeted++;
        }
    }
    resp_format(response,
                "SUMMARY categories=%d total_spend=%" PRId64
                " total_limit=%" PRId64 " over=%" PRId64 " under=%" PRId64
                " exact=%" PRId64 " unbudgeted=%" PRId64,
                count, total_spend, total_limit, over, under, exact, unbudgeted);
}

static int64_t median_value(const int64_t *values, int count)
{
    int middle;
    if (count == 0) {
        return 0;
    }
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t p90_value(const int64_t *values, int count)
{
    int rank;
    if (count == 0) {
        return 0;
    }
    rank = (90 * count + 99) / 100 - 1;
    return values[rank];
}

void met_stats(Response *response, const int64_t *values, int count)
{
    int64_t total = 0;
    int64_t mean = 0;
    int i;
    for (i = 0; i < count; i++) {
        total += values[i];
    }
    if (count > 0) {
        mean = total / count;
    }
    resp_format(response,
                "STATS count=%d mean=%" PRId64 " median=%" PRId64
                " p90=%" PRId64,
                count, mean, median_value(values, count),
                p90_value(values, count));
}

void met_leaderboard(Response *response, const Expense *selected, int count,
                     int64_t overall_total)
{
    int64_t total = 0;
    int64_t share_bp;
    int i;
    for (i = 0; i < count; i++) {
        total += selected[i].amount;
        resp_format(response,
                    "RANK pos=%d id=%s category=%s amount=%" PRId64,
                    i + 1, selected[i].id, selected[i].category,
                    selected[i].amount);
    }
    share_bp = overall_total > 0 ? (total * 10000) / overall_total : 0;
    resp_format(response,
                "LEADERBOARD count=%d amount=%" PRId64 " share_bp=%" PRId64,
                count, total, share_bp);
}
