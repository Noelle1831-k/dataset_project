#include "common.h"

const char *ops_define(Registry *reg, Journal *journal, const ParsedLine *line,
        char *out, size_t cap) {
    const char *allowed[] = {"ex", "condition", "level", "reps", "hold",
        "impact", "name"};
    const char *required[] = {"ex", "condition", "level", "reps", "hold",
        "impact"};
    const char *bad = chk_args(line, allowed, 7, required, 6);
    if (bad) return bad;
    TextResult ex = lex_text(line, "ex", true);
    TextResult condition = lex_text(line, "condition", true);
    if (!ex.ok || !condition.ok) return ex.ok ? condition.error : ex.error;
    IntResult level = lex_int(line, "level", true, 0, 1, 5);
    IntResult reps = lex_int(line, "reps", true, 0, 1, 50);
    IntResult hold = lex_int(line, "hold", true, 0, 0, 60);
    IntResult impact = lex_int(line, "impact", true, 0, 0, 100);
    if (!level.ok || !reps.ok || !hold.ok || !impact.ok) {
        if (!level.ok) return level.error;
        if (!reps.ok) return reps.error;
        if (!hold.ok) return hold.error;
        return impact.error;
    }
    TextResult name = lex_text(line, "name", false);
    if (!name.ok) return name.error;
    if (reg_get_exercise(reg, ex.value) != NULL) return "ERR DUPLICATE";
    Exercise item;
    if (!dom_build_exercise(&item, ex.value, name.present ? name.value : "",
            condition.value, level.value, reps.value, hold.value, impact.value)) {
        return "ERR ARG";
    }
    if (!jrn_record(journal, reg)) return "ERR STATE";
    if (!reg_add_exercise(reg, &item)) return "ERR STATE";
    snprintf(out, cap, "OK DEFINED ex=%s", ex.value);
    return NULL;
}

const char *ops_enroll(Registry *reg, Journal *journal, const ParsedLine *line,
        char *out, size_t cap) {
    const char *allowed[] = {"patient", "ex", "days", "goal"};
    const char *required[] = {"patient", "ex", "days", "goal"};
    const char *bad = chk_args(line, allowed, 4, required, 4);
    if (bad) return bad;
    TextResult patient = lex_text(line, "patient", true);
    TextResult ex = lex_text(line, "ex", true);
    IntResult days = lex_int(line, "days", true, 0, 1, 90);
    IntResult goal = lex_int(line, "goal", true, 0, 1, 50);
    if (!patient.ok || !ex.ok || !days.ok || !goal.ok) {
        if (!patient.ok) return patient.error;
        if (!ex.ok) return ex.error;
        if (!days.ok) return days.error;
        return goal.error;
    }
    if (reg_get_exercise(reg, ex.value) == NULL) return "ERR NOT_FOUND";
    if (reg_get_plan(reg, patient.value) != NULL) return "ERR STATE";
    Enrollment plan = {0};
    snprintf(plan.patient, sizeof(plan.patient), "%s", patient.value);
    snprintf(plan.ex_id, sizeof(plan.ex_id), "%s", ex.value);
    plan.days = days.value;
    plan.goal = goal.value;
    if (!jrn_record(journal, reg)) return "ERR STATE";
    if (!reg_add_plan(reg, &plan)) return "ERR STATE";
    snprintf(out, cap, "OK ENROLLED patient=%s ex=%s", patient.value, ex.value);
    return NULL;
}

const char *ops_log(Registry *reg, Journal *journal, const ParsedLine *line,
        char *out, size_t cap) {
    const char *allowed[] = {"patient", "ex", "reps", "pain", "adherence"};
    const char *required[] = {"patient", "ex", "reps", "pain", "adherence"};
    const char *bad = chk_args(line, allowed, 5, required, 5);
    if (bad) return bad;
    TextResult patient = lex_text(line, "patient", true);
    TextResult ex = lex_text(line, "ex", true);
    IntResult reps = lex_int(line, "reps", true, 0, 0, 200);
    IntResult pain = lex_int(line, "pain", true, 0, 0, 10);
    IntResult adherence = lex_int(line, "adherence", true, 0, 0, 100);
    if (!patient.ok || !ex.ok || !reps.ok || !pain.ok || !adherence.ok) {
        if (!patient.ok) return patient.error;
        if (!ex.ok) return ex.error;
        if (!reps.ok) return reps.error;
        if (!pain.ok) return pain.error;
        return adherence.error;
    }
    const Enrollment *plan = reg_get_plan(reg, patient.value);
    if (plan == NULL) return "ERR NOT_FOUND";
    if (strcmp(plan->ex_id, ex.value) != 0) return "ERR STATE";
    if (dom_session_status(reps.value, pain.value, adherence.value) == ST_BAD_ARG) {
        return "ERR ARG";
    }
    Session item = {0};
    snprintf(item.patient, sizeof(item.patient), "%s", patient.value);
    snprintf(item.ex_id, sizeof(item.ex_id), "%s", ex.value);
    item.reps = reps.value;
    item.pain = pain.value;
    item.adherence = adherence.value;
    if (!jrn_record(journal, reg)) return "ERR STATE";
    if (!reg_add_session(reg, &item)) return "ERR STATE";
    snprintf(out, cap, "OK LOGGED patient=%s sessions=%" PRId64, patient.value,
        reg_patient_sessions(reg, patient.value));
    return NULL;
}

int ops_alert_count(const Registry *reg, const char *patient) {
    Stats stats;
    if (!met_summarize(reg, patient, &stats) || !stats.found || stats.empty) return 0;
    int count = 0;
    if (stats.pain_tenths >= 70) count += 1;
    if (stats.adherence < 60) count += 1;
    if (stats.completion < 50) count += 1;
    return count;
}
