#include "common.h"

static const i64 ALERT_STRAIN = 6000;

StatusCode ops_create(Registry *reg, Journal *journal, const char *id,
                      const char *sport, const char *goal, int weeks,
                      int weekly, OutputLines *out)
{
    Plan plan;
    char text[LINE_CAP];
    if (reg_find(reg, id) != NULL) {
        met_add_text(out, "ERR DUP_ID");
        return ST_DUP_ID;
    }
    if (reg_count(reg) >= MAX_PLANS) {
        met_add_text(out, "ERR CAPACITY");
        return ST_CAPACITY;
    }
    dom_plan_init(&plan, id, sport, goal, weeks, weekly);
    if (!jrn_record(journal, "PLAN", id, 0, "")) {
        met_add_text(out, "ERR JOURNAL_FULL");
        return ST_JOURNAL_FULL;
    }
    (void)reg_add(reg, &plan);
    snprintf(text, sizeof(text),
             "OK PLAN id=%s sport=%s goal=%s weeks=%d weekly=%d capacity=%" PRId64,
             id, sport, goal, weeks, weekly, dom_capacity(&plan));
    met_add_text(out, text);
    return ST_OK;
}

StatusCode ops_log(Registry *reg, Journal *journal, const char *id, int sets,
                   int reps, int load, int rpe, OutputLines *out)
{
    Plan *plan = reg_find(reg, id);
    Session session;
    char text[LINE_CAP];
    i64 total = 0;
    int index;
    if (plan == NULL) {
        met_add_text(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if ((i64)plan->session_count >= dom_capacity(plan)) {
        met_add_text(out, "ERR CAPACITY");
        return ST_CAPACITY;
    }
    if (!jrn_record(journal, "LOG", id, 0, "")) {
        met_add_text(out, "ERR JOURNAL_FULL");
        return ST_JOURNAL_FULL;
    }
    dom_make_session(plan->session_count + 1, sets, reps, load, rpe, &session);
    plan->sessions[plan->session_count] = session;
    ++plan->session_count;
    for (index = 0; index < plan->session_count; ++index) {
        total += plan->sessions[index].strain;
    }
    snprintf(text, sizeof(text),
             "OK LOG id=%s seq=%d volume=%" PRId64 " strain=%" PRId64
             " total=%" PRId64,
             id, session.seq, session.volume, session.strain, total);
    met_add_text(out, text);
    if (session.strain >= ALERT_STRAIN) {
        snprintf(text, sizeof(text),
                 "ALERT HIGH_STRAIN id=%s strain=%" PRId64, id, session.strain);
        met_add_text(out, text);
    }
    return ST_OK;
}

StatusCode ops_adjust(Registry *reg, Journal *journal, const char *id,
                      int weekly, const char *goal, OutputLines *out)
{
    Plan *plan = reg_find(reg, id);
    i64 new_capacity;
    char text[LINE_CAP];
    if (plan == NULL) {
        met_add_text(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    new_capacity = (i64)plan->weeks * weekly;
    if (new_capacity < (i64)plan->session_count) {
        met_add_text(out, "ERR CAPACITY");
        return ST_CAPACITY;
    }
    if (!jrn_record(journal, "ADJUST", id, plan->weekly, plan->goal)) {
        met_add_text(out, "ERR JOURNAL_FULL");
        return ST_JOURNAL_FULL;
    }
    plan->weekly = weekly;
    strcpy(plan->goal, goal);
    snprintf(text, sizeof(text),
             "OK ADJUST id=%s weekly=%d goal=%s capacity=%" PRId64,
             id, weekly, goal, new_capacity);
    met_add_text(out, text);
    return ST_OK;
}
