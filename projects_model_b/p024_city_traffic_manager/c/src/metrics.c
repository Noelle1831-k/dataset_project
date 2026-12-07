#include "common.h"

static const char *REPORT_KEYS[] = {""};

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static int64_t mean_bps(const int64_t *values, int count) {
    int i;
    int64_t total = 0;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) total += values[i];
    return total / count;
}

static int64_t median_bps(int64_t *values, int count) {
    int middle;
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
    middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int met_report(const Registry *reg, const Journal *journal, const Command *cmd,
               Output *out) {
    Asset *assets[MAX_ASSETS];
    Registry *mutable_reg = (Registry *)reg;
    int count = reg_sorted(mutable_reg, assets, MAX_ASSETS);
    int64_t utils[MAX_ASSETS];
    int64_t flow;
    int64_t capacity;
    int64_t peak_util = -1;
    int64_t cutoff;
    int64_t alerts = 0;
    const char *peak_id = "NONE";
    int i;
    (void)REPORT_KEYS;
    if (!lex_reject(cmd, REPORT_KEYS, 0)) return 0;
    for (i = 0; i < count; ++i) {
        utils[i] = dom_util(assets[i]);
        if (utils[i] > peak_util ||
            (utils[i] == peak_util && strcmp(assets[i]->ident, peak_id) < 0)) {
            peak_util = utils[i];
            peak_id = assets[i]->ident;
        }
    }
    if (count == 0) peak_util = 0;
    reg_totals(reg, &flow, &capacity);
    cutoff = dom_alert_cutoff(reg->mode);
    for (i = 0; i < count; ++i) {
        if (utils[i] > cutoff) alerts += 1;
    }
    out_addf(out,
             "REPORT tick=%" PRId64 " cap=%" PRId64 " mode=%s assets=%d"
             " flow=%" PRId64 " capacity=%" PRId64 " mean_util=%" PRId64
             " median_util=%" PRId64 " peak=%s peak_util=%" PRId64
             " alerts=%" PRId64 " history=%" PRId64,
             reg->tick, reg->capacity, dom_mode_name(reg->mode), count, flow,
             capacity, mean_bps(utils, count), median_bps(utils, count), peak_id,
             peak_util, alerts, jrn_size(journal));
    return 1;
}
