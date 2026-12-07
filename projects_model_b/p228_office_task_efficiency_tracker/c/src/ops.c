#include "common.h"

static const char *const OPS_ADD_KEYS[] = { "id", "cat", "est", "due" };
static const char *const OPS_LOG_KEYS[] = { "id", "min", "focus" };
static const char *const OPS_DONE_KEYS[] = { "id" };
static const char *const OPS_REMOVE_KEYS[] = { "id" };
static const char *const OPS_ROLLBACK_KEYS[] = { "n" };

static StatusCode ops_guard(Registry *reg, Journal *journal)
{
    if (reg_is_full(reg) || jrn_is_full(journal)) {
        return ST_STATE;
    }
    return ST_OK;
}

StatusCode ops_add(Registry *reg, Journal *journal, const LexCommand *cmd)
{
    const char *tid = NULL;
    const char *cat_text = NULL;
    char cat[WORD_MAX];
    int64_t est = 0;
    int64_t due = 0;
    int64_t tick;
    DomTask task;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, OPS_ADD_KEYS, 4);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require(cmd, "id", &tid);
    if (rc != ST_OK) {
        return rc;
    }
    if (!lex_is_valid_id(tid)) {
        return ST_BAD_ARG;
    }
    rc = lex_require(cmd, "cat", &cat_text);
    if (rc != ST_OK) {
        return rc;
    }
    rc = dom_category(cat_text, cat);
    if (rc != ST_OK) {
        return ST_BAD_ARG;
    }
    rc = lex_require_int(cmd, "est", 0, DOM_MAX_INT, &est);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require_int(cmd, "due", 0, DOM_MAX_INT, &due);
    if (rc != ST_OK) {
        return rc;
    }
    rc = ops_guard(reg, journal);
    if (rc != ST_OK) {
        return rc;
    }
    if (reg_has(reg, tid)) {
        return ST_DUP;
    }
    dom_init(&task, tid, cat, est, due);
    rc = reg_add(reg, &task);
    if (rc != ST_OK) {
        return rc;
    }
    tick = jrn_push(journal, JRN_ADD, tid, &task);
    printf("OK ADD id=%s seq=%" PRId64 "\n", tid, tick);
    return ST_OK;
}

StatusCode ops_log(Registry *reg, Journal *journal, const LexCommand *cmd)
{
    const char *tid = NULL;
    int64_t minutes = 0;
    int64_t focus = 0;
    DomTask *task;
    DomTask snapshot;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, OPS_LOG_KEYS, 3);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require(cmd, "id", &tid);
    if (rc != ST_OK) {
        return rc;
    }
    if (!lex_is_valid_id(tid)) {
        return ST_BAD_ARG;
    }
    rc = lex_require_int(cmd, "min", 1, DOM_LOG_MAX_MIN, &minutes);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_optional_int(cmd, "focus", 0, 10000, DOM_FOCUS_DEFAULT, &focus);
    if (rc != ST_OK) {
        return rc;
    }
    rc = ops_guard(reg, journal);
    if (rc != ST_OK) {
        return rc;
    }
    task = reg_get(reg, tid);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (task->done) {
        return ST_STATE;
    }
    snapshot = *task;
    dom_add_time(task, minutes, focus);
    jrn_push(journal, JRN_LOG, tid, &snapshot);
    printf("OK LOG id=%s spent=%" PRId64 " focus=%" PRId64 "\n", tid,
           task->spent, dom_focus_avg(task));
    return ST_OK;
}

StatusCode ops_done(Registry *reg, Journal *journal, const LexCommand *cmd)
{
    const char *tid = NULL;
    int64_t tick;
    DomTask *task;
    DomTask snapshot;
    char alert[OUT_LINE_MAX];
    StatusCode rc;

    rc = lex_reject_unknown(cmd, OPS_DONE_KEYS, 1);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require(cmd, "id", &tid);
    if (rc != ST_OK) {
        return rc;
    }
    if (!lex_is_valid_id(tid)) {
        return ST_BAD_ARG;
    }
    rc = ops_guard(reg, journal);
    if (rc != ST_OK) {
        return rc;
    }
    task = reg_get(reg, tid);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (task->done) {
        return ST_STATE;
    }
    snapshot = *task;
    tick = jrn_push(journal, JRN_DONE, tid, &snapshot);
    task->done = true;
    task->done_at = tick;
    reg->completed++;
    printf("OK DONE id=%s at=%" PRId64 " score=%" PRId64 "\n", tid, task->done_at,
           dom_score(task));
    if (dom_alert(task, alert, sizeof(alert))) {
        printf("%s\n", alert);
    }
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const LexCommand *cmd)
{
    const char *tid = NULL;
    DomTask *task;
    DomTask snapshot;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, OPS_REMOVE_KEYS, 1);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require(cmd, "id", &tid);
    if (rc != ST_OK) {
        return rc;
    }
    if (!lex_is_valid_id(tid)) {
        return ST_BAD_ARG;
    }
    rc = ops_guard(reg, journal);
    if (rc != ST_OK) {
        return rc;
    }
    task = reg_get(reg, tid);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    snapshot = *task;
    reg_remove(reg, tid);
    jrn_push(journal, JRN_REMOVE, tid, &snapshot);
    printf("OK REMOVE id=%s\n", tid);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const LexCommand *cmd)
{
    int64_t steps = 0;
    int64_t applied;
    StatusCode rc;

    rc = lex_reject_unknown(cmd, OPS_ROLLBACK_KEYS, 1);
    if (rc != ST_OK) {
        return rc;
    }
    rc = lex_require_int(cmd, "n", 1, DOM_MAX_INT, &steps);
    if (rc != ST_OK) {
        return rc;
    }
    if (jrn_size(journal) == 0) {
        return ST_EMPTY;
    }
    if (steps > (int64_t)jrn_size(journal)) {
        return ST_RANGE;
    }
    applied = jrn_rollback(journal, reg, steps);
    printf("OK ROLLBACK steps=%" PRId64 " seq=%" PRId64 "\n", applied,
           journal->now);
    return ST_OK;
}
