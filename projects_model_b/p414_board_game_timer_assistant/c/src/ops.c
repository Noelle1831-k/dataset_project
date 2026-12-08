#include "common.h"

static Timer *require(Engine *engine, const char *ident, CliError *err)
{
    Timer *timer = reg_get(&engine->registry, ident);
    if (timer == NULL) {
        err_set(err, ST_NOT_FOUND, "id=%s", ident);
    }
    return timer;
}

StatusCode ops_register(Engine *engine, const char *ident, const char *phase,
                        int64_t turns, int64_t budget, int64_t alert,
                        OutBuf *out, CliError *err)
{
    Timer timer;
    if (reg_get(&engine->registry, ident) != NULL) {
        err_set(err, ST_DUP, "id=%s", ident);
        return ST_DUP;
    }
    dom_create(&timer, ident, phase, turns, budget, alert);
    if (!reg_add(&engine->registry, &timer)) {
        err_set(err, ST_DUP, "id=%s", ident);
        return ST_DUP;
    }
    jrn_record(&engine->journal, "REGISTER", ident, false, &timer);
    engine->commands += 1;
    out_line(out, "OK REGISTER id=%s phase=%s turns=%" PRId64
             " budget=%" PRId64 " alert=%" PRId64,
             ident, phase, turns, budget, alert);
    return ST_OK;
}

StatusCode ops_tick(Engine *engine, const char *ident, int64_t seconds,
                    OutBuf *out, CliError *err)
{
    Timer *timer = require(engine, ident, err);
    Timer before;
    int64_t ended = 0;
    bool alerted = false;
    if (timer == NULL) {
        return ST_NOT_FOUND;
    }
    before = *timer;
    if (!dom_consume(timer, seconds, &ended, &alerted)) {
        err_set(err, ST_STATE, "id=%s", ident);
        return ST_STATE;
    }
    (void)ended;
    jrn_record(&engine->journal, "TICK", ident, true, &before);
    engine->commands += 1;
    engine->ticks += 1;
    if (alerted) {
        out_line(out, "ALERT id=%s remaining=%" PRId64, ident,
                 dom_remaining(timer));
    }
    out_line(out, "OK TICK id=%s used=%" PRId64 " remaining=%" PRId64
             " turns=%" PRId64 " state=%s",
             ident, timer->used, dom_remaining(timer), timer->turns,
             dom_state_name(timer->state));
    return ST_OK;
}

StatusCode ops_hold(Engine *engine, const char *ident, OutBuf *out,
                    CliError *err)
{
    Timer *timer = require(engine, ident, err);
    Timer before;
    if (timer == NULL) {
        return ST_NOT_FOUND;
    }
    before = *timer;
    if (!dom_hold(timer)) {
        err_set(err, ST_STATE, "id=%s", ident);
        return ST_STATE;
    }
    jrn_record(&engine->journal, "HOLD", ident, true, &before);
    engine->commands += 1;
    out_line(out, "OK HOLD id=%s state=%s", ident, dom_state_name(timer->state));
    return ST_OK;
}

StatusCode ops_resume(Engine *engine, const char *ident, OutBuf *out,
                      CliError *err)
{
    Timer *timer = require(engine, ident, err);
    Timer before;
    if (timer == NULL) {
        return ST_NOT_FOUND;
    }
    before = *timer;
    if (!dom_resume(timer)) {
        err_set(err, ST_STATE, "id=%s", ident);
        return ST_STATE;
    }
    jrn_record(&engine->journal, "RESUME", ident, true, &before);
    engine->commands += 1;
    out_line(out, "OK RESUME id=%s state=%s", ident,
             dom_state_name(timer->state));
    return ST_OK;
}

StatusCode ops_next(Engine *engine, const char *ident, OutBuf *out,
                    CliError *err)
{
    Timer *timer = require(engine, ident, err);
    Timer before;
    if (timer == NULL) {
        return ST_NOT_FOUND;
    }
    before = *timer;
    if (!dom_end_turn(timer)) {
        err_set(err, ST_STATE, "id=%s", ident);
        return ST_STATE;
    }
    jrn_record(&engine->journal, "NEXT", ident, true, &before);
    engine->commands += 1;
    out_line(out, "OK NEXT id=%s turns=%" PRId64 " state=%s", ident,
             timer->turns, dom_state_name(timer->state));
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int64_t count, OutBuf *out,
                        CliError *err)
{
    int amount = (int)count;
    int offset;
    if (count < 1) {
        err_set(err, ST_BAD_ARG, "range=n");
        return ST_BAD_ARG;
    }
    if (!jrn_can_take(&engine->journal, amount)) {
        err_set(err, ST_RANGE, "n=%" PRId64, count);
        return ST_RANGE;
    }
    for (offset = 1; offset <= amount; offset += 1) {
        JournalEntry *entry = jrn_back(&engine->journal, offset);
        reg_restore(&engine->registry, entry->ident, entry->present,
                    &entry->before);
    }
    jrn_drop(&engine->journal, amount);
    engine->rollbacks += 1;
    engine->commands += 1;
    out_line(out, "OK ROLLBACK n=%" PRId64 " restored=%d timers=%d",
             count, amount, reg_size(&engine->registry));
    return ST_OK;
}

StatusCode ops_filter(const Engine *engine, const char *phase,
                      const char *state, int band, OutBuf *out)
{
    Timer items[MAX_TIMERS];
    Timer rows[MAX_TIMERS];
    int count = reg_copy(&engine->registry, items, MAX_TIMERS);
    int matched = srch_select(items, count, phase, state, band, rows, MAX_TIMERS);
    met_filter(rows, matched, out);
    return ST_OK;
}

StatusCode ops_rank(const Engine *engine, int64_t limit, const char *phase,
                    OutBuf *out)
{
    Timer items[MAX_TIMERS];
    Timer rows[MAX_TIMERS];
    int count = reg_copy(&engine->registry, items, MAX_TIMERS);
    int matched = srch_topk(items, count, limit, phase, rows, MAX_TIMERS);
    met_rank(rows, matched, out);
    return ST_OK;
}

StatusCode ops_report(Engine *engine, const char *ident, OutBuf *out,
                      CliError *err)
{
    Timer *timer = require(engine, ident, err);
    if (timer == NULL) {
        return ST_NOT_FOUND;
    }
    out_line(out, "REPORT id=%s phase=%s state=%s turns=%" PRId64
             " used=%" PRId64 " budget=%" PRId64 " alert=%" PRId64
             " elapsed=%" PRId64 " alerts=%" PRId64 " flagged=%s",
             timer->ident, timer->phase, dom_state_name(timer->state),
             timer->turns, timer->used, timer->budget, timer->alert,
             timer->elapsed, timer->alerts, timer->flagged ? "yes" : "no");
    return ST_OK;
}

StatusCode ops_stats(const Engine *engine, OutBuf *out)
{
    Timer items[MAX_TIMERS];
    int count = reg_copy(&engine->registry, items, MAX_TIMERS);
    met_stats(items, count, engine->ticks, engine->rollbacks, out);
    return ST_OK;
}
