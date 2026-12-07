#include "common.h"
#include <stdarg.h>

static int64_t sorted_scratch[MAX_ENTRIES];

static int compare_int64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t *sort_values(const int64_t *values, int n)
{
    for (int i = 0; i < n; i += 1) {
        sorted_scratch[i] = values[i];
    }
    qsort(sorted_scratch, (size_t)n, sizeof(int64_t), compare_int64);
    return sorted_scratch;
}

void out_init(LineBuf *buf)
{
    buf->count = 0;
}

void out_add(LineBuf *buf, const char *fmt, ...)
{
    if (buf->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf->lines[buf->count], MAX_LINE_LEN, fmt, args);
    va_end(args);
    buf->count += 1;
}

int64_t met_percentile90(const int64_t *values, int n)
{
    if (n <= 0) {
        return 0;
    }
    const int64_t *sorted = sort_values(values, n);
    int64_t index = (90 * (int64_t)n + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= n) {
        index = n - 1;
    }
    return sorted[index];
}

int64_t met_median(const int64_t *values, int n)
{
    if (n <= 0) {
        return 0;
    }
    const int64_t *sorted = sort_values(values, n);
    if (n % 2 == 1) {
        return sorted[n / 2];
    }
    return (sorted[n / 2 - 1] + sorted[n / 2]) / 2;
}

void met_rollup(const DomEntry *entries, int n, ReportStats *stats)
{
    memset(stats, 0, sizeof(*stats));
    if (n <= 0) {
        return;
    }
    int64_t total_sev = 0;
    int64_t total_dur = 0;
    int64_t max_sev = 0;
    int64_t durations[MAX_ENTRIES];
    for (int i = 0; i < n; i += 1) {
        total_sev += entries[i].severity;
        total_dur += entries[i].duration;
        durations[i] = entries[i].duration;
        if (entries[i].severity > max_sev) {
            max_sev = entries[i].severity;
        }
    }
    stats->valid = true;
    stats->count = n;
    stats->avg_bp = total_sev * 1000 / n;
    stats->max_sev = max_sev;
    stats->total_dur = total_dur;
    stats->med_dur = met_median(durations, n);
    stats->p90_dur = met_percentile90(durations, n);
}

StatusCode met_parse_report(const LexParsed *parsed, char *key, size_t keycap,
                            char *value, size_t valcap)
{
    static const char *const OPT[] = {"patient", "symptom"};
    StatusCode code = lex_require(parsed, NULL, 0, OPT, 2);
    if (code != ST_OK) {
        return code;
    }
    bool has_patient = lex_has(parsed, "patient");
    bool has_symptom = lex_has(parsed, "symptom");
    if (has_patient == has_symptom) {
        return ST_SYNTAX;
    }
    if (has_patient) {
        snprintf(key, keycap, "patient");
        code = lex_decode_name(lex_field(parsed, "patient"), value);
    } else {
        snprintf(key, keycap, "symptom");
        code = lex_decode_name(lex_field(parsed, "symptom"), value);
    }
    (void)valcap;
    return code;
}

void met_render_report(const char *key, const char *value, const ReportStats *stats, LineBuf *out)
{
    if (!stats->valid) {
        out_add(out, "ERR EMPTY");
        return;
    }
    out_add(out, "REPORT %s=%s count=%" PRId64 " avg_sev_bp=%" PRId64
                 " max_sev=%" PRId64 " total_dur=%" PRId64
                 " med_dur=%" PRId64 " p90_dur=%" PRId64,
            key, value, stats->count, stats->avg_bp, stats->max_sev,
            stats->total_dur, stats->med_dur, stats->p90_dur);
}

const char *met_severity_band(int64_t avg_bp)
{
    if (avg_bp >= 8000) {
        return "critical";
    }
    if (avg_bp >= 6000) {
        return "elevated";
    }
    if (avg_bp >= 4000) {
        return "moderate";
    }
    return "low";
}

int64_t met_clamp_severity(int64_t value)
{
    if (value < SEV_MIN) {
        return SEV_MIN;
    }
    if (value > SEV_MAX) {
        return SEV_MAX;
    }
    return value;
}
