#include "common.h"

void out_init(OutLines *out) {
    out->count = 0;
}

void out_add(OutLines *out, const char *format, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], MAX_LINE_LEN, format, args);
    va_end(args);
    out->count += 1;
}

int64_t met_stability(const Session *session) {
    int64_t penalty = dom_spread(session) * 60;
    if (penalty > CALIBRATION_HIGH) {
        penalty = CALIBRATION_HIGH;
    }
    return (int64_t)CALIBRATION_HIGH - penalty;
}

int64_t met_activity(const Session *session) {
    int64_t raw = (int64_t)session->trial_count * 700 +
                  dom_density_bonus(session->trial_count);
    if (raw > CALIBRATION_HIGH) {
        raw = CALIBRATION_HIGH;
    }
    return raw;
}

int64_t met_score(const Session *session) {
    const int64_t total = session->calibration + met_stability(session) +
                          met_activity(session);
    return total / 3;
}

int64_t met_percentile_index(int64_t count, int64_t percent) {
    if (count <= 0) {
        return 0;
    }
    return ((count - 1) * percent) / 100;
}

static void met_sort_scores(int64_t *values, int count) {
    for (int index = 1; index < count; ++index) {
        const int64_t key = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > key) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = key;
    }
}

void met_rollup(const Registry *reg, ScoreStats *out) {
    int64_t scores[MAX_SESSIONS];
    int count = 0;
    int64_t total = 0;
    memset(out, 0, sizeof(*out));
    for (int index = 0; index < reg->state.count; ++index) {
        const int64_t score = met_score(&reg->state.sessions[index]);
        scores[count] = score;
        count += 1;
        total += score;
    }
    met_sort_scores(scores, count);
    out->sessions = (int64_t)count;
    out->trials = reg_total_trials(reg);
    out->outliers = reg_total_outliers(reg);
    if (count > 0) {
        out->mean = total / (int64_t)count;
        out->median = scores[(count - 1) / 2];
        out->p90 = scores[(int)met_percentile_index((int64_t)count, 90)];
    }
}

void met_scan_row(OutLines *out, const Session *session) {
    out_add(out, "S %s %s %" PRId64 " %" PRId64 " %d", session->sid,
            dom_name(session->domain), met_score(session), dom_median(session),
            session->trial_count);
}

void met_rank_row(OutLines *out, int position, const Session *session) {
    out_add(out, "R %d %s %" PRId64 " %" PRId64, position, session->sid,
            met_score(session), session->calibration);
}

void met_stats(OutLines *out, const Registry *reg) {
    ScoreStats stats;
    int64_t counts[DOM_COUNT];
    met_rollup(reg, &stats);
    reg_counts(reg, counts);
    out_add(out, "STATS sessions=%" PRId64 " trials=%" PRId64
                 " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
                 " outliers=%" PRId64,
            stats.sessions, stats.trials, stats.mean, stats.median, stats.p90,
            stats.outliers);
    out_add(out, "DOMAIN physics=%" PRId64 " chemistry=%" PRId64 " biology=%" PRId64,
            counts[DOM_PHYSICS], counts[DOM_CHEMISTRY], counts[DOM_BIOLOGY]);
}
