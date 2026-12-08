#include "common.h"

static bool ops_apply_level_policy(Exercise *ex) {
    if (ex->streak < 3) {
        return false;
    }
    if (ex->level >= 5) {
        return false;
    }
    ex->level++;
    ex->streak = 0;
    ex->level_ups++;
    return true;
}

StatusCode ops_register(Registry *reg, JournalLog *jrn, const char *eid, Mode mode,
                        int64_t level, int64_t seed, char *out, size_t cap) {
    if (reg_has(reg, eid)) {
        return ST_DUPLICATE;
    }
    Exercise ex = dom_build_exercise(eid, mode, level, seed);
    StatusCode status = reg_add(reg, &ex);
    if (status != ST_OK) {
        return status;
    }
    jrn_record_create(jrn, ex.id);
    met_register_line(&ex, out, cap);
    return ST_OK;
}

StatusCode ops_answer(Registry *reg, JournalLog *jrn, const char *eid, int64_t value,
                      int64_t latency, char *out, size_t cap) {
    Exercise *ex = reg_get(reg, eid);
    if (ex == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t q = ex->attempts;
    int64_t expected = dom_expected_answer(ex, q);
    Exercise snapshot = *ex;
    int64_t latency_size = reg_latency_count(reg);
    int64_t hit = 0;
    ex->attempts++;
    ex->latency_total += latency;
    if (value == expected) {
        hit = 1;
        ex->correct++;
        ex->streak++;
        if (ex->streak > ex->best_streak) {
            ex->best_streak = ex->streak;
        }
        ops_apply_level_policy(ex);
    } else {
        ex->streak = 0;
    }
    reg_record_latency(reg, latency);
    jrn_record_answer(jrn, eid, &snapshot, latency_size);
    met_answer_line(ex, q, expected, value, hit, out, cap);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, JournalLog *jrn, int64_t steps, char *out, size_t cap) {
    if (jrn_count(jrn) == 0) {
        return ST_JOURNAL;
    }
    if (steps > (int64_t)jrn_count(jrn)) {
        return ST_JOURNAL;
    }
    int64_t reverted = jrn_replay(jrn, reg, steps);
    snprintf(out, cap, "OK ROLLBACK reverted=%" PRId64 " remaining=%d", reverted, jrn_count(jrn));
    return ST_OK;
}
