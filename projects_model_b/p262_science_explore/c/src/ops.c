#include "common.h"

static int ops_commit(OperationEngine *eng, const char *action, const char *sid,
                      Ctx *ctx) {
    LabState state;
    reg_write_state(eng->reg, &state);
    return jrn_record(eng->jrn, action, sid, &state, ctx);
}

int ops_register(OperationEngine *eng, const char *sid, DomId domain,
                 InsId instrument, int64_t calibration, OutLines *out, Ctx *ctx) {
    Session session;
    if (dom_build(sid, domain, instrument, calibration, &session, ctx) != 0) {
        return -1;
    }
    if (reg_find(eng->reg, sid) != NULL) {
        return ctx_fail(ctx, ST_DUPLICATE, "DUPLICATE");
    }
    if (ops_commit(eng, "REGISTER", sid, ctx) != 0) {
        return -1;
    }
    reg_add(eng->reg, &session, ctx);
    out_add(out, "OK REGISTER %s domain=%s instrument=%s", sid, dom_name(domain),
            dom_instrument_name(instrument));
    return 0;
}

int ops_measure(OperationEngine *eng, const char *sid, int64_t value,
                OutLines *out, Ctx *ctx) {
    Session *session = reg_find(eng->reg, sid);
    if (session == NULL) {
        return ctx_fail(ctx, ST_NOT_FOUND, "NOT_FOUND");
    }
    if (dom_check_trial(value, session->trial_count, ctx) != 0) {
        return -1;
    }
    if (ops_commit(eng, "MEASURE", sid, ctx) != 0) {
        return -1;
    }
    session->trials[session->trial_count] = value;
    session->trial_count += 1;
    const int64_t score = met_score(session);
    out_add(out, "OK MEASURE %s n=%d median=%" PRId64, sid, session->trial_count,
            dom_median(session));
    if (score >= ALERT_THRESHOLD) {
        out_add(out, "ALERT %s score=%" PRId64 " class=%s", sid, score,
                dom_classify(session, score));
    }
    return 0;
}

int ops_amend(OperationEngine *eng, const char *sid, int64_t index, int64_t value,
              OutLines *out, Ctx *ctx) {
    Session *session = reg_find(eng->reg, sid);
    if (session == NULL) {
        return ctx_fail(ctx, ST_NOT_FOUND, "NOT_FOUND");
    }
    if (index < 1 || index > (int64_t)session->trial_count) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    if (value < TRIAL_LOW || value > TRIAL_HIGH) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    if (ops_commit(eng, "AMEND", sid, ctx) != 0) {
        return -1;
    }
    session->trials[(int)index - 1] = value;
    const int64_t score = met_score(session);
    out_add(out, "OK AMEND %s idx=%" PRId64 " value=%" PRId64 " median=%" PRId64,
            sid, index, value, dom_median(session));
    if (score >= ALERT_THRESHOLD) {
        out_add(out, "ALERT %s score=%" PRId64 " class=%s", sid, score,
                dom_classify(session, score));
    }
    return 0;
}

int ops_discard(OperationEngine *eng, const char *sid, OutLines *out, Ctx *ctx) {
    if (reg_find(eng->reg, sid) == NULL) {
        return ctx_fail(ctx, ST_NOT_FOUND, "NOT_FOUND");
    }
    if (ops_commit(eng, "DISCARD", sid, ctx) != 0) {
        return -1;
    }
    reg_remove(eng->reg, sid);
    out_add(out, "OK DISCARD %s count=%d", sid, reg_count(eng->reg));
    return 0;
}

int ops_rollback(OperationEngine *eng, int64_t steps, OutLines *out, Ctx *ctx) {
    LabState restored;
    if (steps < 1) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    const int applied = jrn_rollback(eng->jrn, (int)steps, &restored);
    if (applied == 0) {
        return ctx_fail(ctx, ST_EMPTY, "EMPTY");
    }
    reg_restore(eng->reg, &restored);
    out_add(out, "OK ROLLBACK applied=%d depth=%d", applied, jrn_depth(eng->jrn));
    return 0;
}
