#include "common.h"

void met_respond(Response *resp, const char *format, ...)
{
    if (resp->count >= RESP_MAX) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(resp->lines[resp->count], RESP_LINE_MAX, format, args);
    va_end(args);
    resp->count++;
}

static int compare_numbers(const void *left, const void *right)
{
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

long long met_median(const long long *values, int count)
{
    if (count == 0) {
        return 0;
    }
    long long *ordered = malloc((size_t)count * sizeof(long long));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(long long));
    qsort(ordered, (size_t)count, sizeof(long long), compare_numbers);
    long long result;
    if (count % 2 == 1) {
        result = ordered[count / 2];
    } else {
        result = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
    free(ordered);
    return result;
}

long long met_percentile90(const long long *values, int count)
{
    if (count == 0) {
        return 0;
    }
    long long *ordered = malloc((size_t)count * sizeof(long long));
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(long long));
    qsort(ordered, (size_t)count, sizeof(long long), compare_numbers);
    int index = (count - 1) * 90 / 100;
    long long result = ordered[index];
    free(ordered);
    return result;
}

void met_summarize(const Entry **entries, int count, const char *label, Summary *out)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->label, label, TOKEN_MAX - 1);
    out->count = count;
    long long *expenses = count > 0 ? malloc((size_t)count * sizeof(long long)) : NULL;
    int expense_count = 0;
    for (int index = 0; index < count; index++) {
        const Entry *entry = entries[index];
        if (entry->kind == DOM_INCOME) {
            out->income += entry->amt;
        } else {
            out->expense += entry->amt;
            if (expenses != NULL) {
                expenses[expense_count++] = entry->amt;
            }
        }
    }
    out->net = out->income - out->expense;
    out->savings_bp = dom_signed_bp(out->net, out->income);
    out->avg = expense_count > 0 ? out->expense / expense_count : 0;
    out->median = met_median(expenses, expense_count);
    out->p90 = met_percentile90(expenses, expense_count);
    free(expenses);
}

void met_format_report(const Summary *summary, Response *resp)
{
    met_respond(resp,
                "REPORT period=%s entries=%d income=%lld expense=%lld net=%lld "
                "savings_bp=%lld avg_expense=%lld median_expense=%lld p90_expense=%lld",
                summary->label, summary->count, summary->income, summary->expense,
                summary->net, summary->savings_bp, summary->avg, summary->median,
                summary->p90);
}

void met_format_leaderboard(const char *metric, const RowList *rows, const char *unit,
                            Response *resp)
{
    met_respond(resp, "LEADERBOARD metric=%s count=%d", metric, rows->count);
    int rank = 1;
    for (int index = 0; index < rows->count; index++) {
        met_respond(resp, "%d. %s %lld %s", rank, rows->rows[index].key,
                    rows->rows[index].value, unit);
        rank++;
    }
}
