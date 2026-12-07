#include "common.h"

void lb_reset(LineBuf *buf)
{
    buf->count = 0;
}

void lb_add(LineBuf *buf, const char *text)
{
    size_t length = strlen(text);

    if (buf->count >= LINE_COUNT) {
        return;
    }
    if (length >= (size_t)LINE_LEN) {
        length = (size_t)LINE_LEN - 1;
    }
    memcpy(buf->lines[buf->count], text, length);
    buf->lines[buf->count][length] = '\0';
    buf->count += 1;
}

void lb_addf(LineBuf *buf, const char *fmt, ...)
{
    va_list args;
    char *target = NULL;

    if (buf->count >= LINE_COUNT) {
        return;
    }
    target = buf->lines[buf->count];
    va_start(args, fmt);
    vsnprintf(target, LINE_LEN, fmt, args);
    va_end(args);
    buf->count += 1;
}

static int i64_compare(const void *left, const void *right)
{
    int64_t x = *(const int64_t *)left;
    int64_t y = *(const int64_t *)right;

    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

StatusCode met_describe(const int64_t *values, int count, Stats *out,
                        CliErr *err)
{
    int64_t ordered[MAX_OBS];
    int64_t total = 0;
    int index = 0;

    if (count <= 0) {
        return err_set(err, "EMPTY");
    }
    for (index = 0; index < count; index += 1) {
        ordered[index] = values[index];
        total += values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), i64_compare);
    out->n = count;
    out->mean_mu = srch_trunc_div(total * 1000, (int64_t)count);
    if (count % 2 == 1) {
        out->median_mu = ordered[count / 2] * 1000;
    } else {
        int64_t low = ordered[count / 2 - 1];
        int64_t high = ordered[count / 2];
        out->median_mu = srch_trunc_div((low + high) * 1000, 2);
    }
    out->lowest = ordered[0];
    out->highest = ordered[count - 1];
    out->spread = out->highest - out->lowest;
    return ST_OK;
}

void met_format_correlate(const CorrResult *entry, LineBuf *out)
{
    lb_addf(out, "OK CORRELATE a=%s b=%s n=%" PRId64 " r_bp=%" PRId64
                  " dir=%s class=%s",
            entry->a, entry->b, entry->n, entry->r_bp, entry->dir, entry->klass);
}

void met_format_report(const char *var_name, const Stats *stats, LineBuf *out)
{
    lb_addf(out, "OK REPORT var=%s n=%" PRId64 " mean_mu=%" PRId64
                  " median_mu=%" PRId64 " min=%" PRId64 " max=%" PRId64
                  " spread=%" PRId64,
            var_name, stats->n, stats->mean_mu, stats->median_mu, stats->lowest,
            stats->highest, stats->spread);
}

void met_format_pair(int position, const CorrResult *entry, LineBuf *out)
{
    lb_addf(out, "PAIR rank=%d a=%s b=%s r_bp=%" PRId64 " n=%" PRId64
                  " class=%s",
            position, entry->a, entry->b, entry->r_bp, entry->n, entry->klass);
}

void met_format_error(const char *code, LineBuf *out)
{
    lb_addf(out, "ERR %s", code);
}
