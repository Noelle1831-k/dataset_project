#include "common.h"

static const char *ops_status_text(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_LIMIT: return "LIMIT";
        case ST_SYNTAX: return "SYNTAX";
        case ST_VALUE: return "VALUE";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_BAD_RANGE: return "BAD_RANGE";
        default: return "ERROR";
    }
}

static StatusCode ops_fail(FILE *out, StatusCode code) {
    fprintf(out, "ERR %s\n", ops_status_text(code));
    return code;
}

static void ops_build(Condition *cond, const char *id, const char *name,
                      int acuity, int weight,
                      char syms[][P418_MAX_SYM_LEN], int nsyms) {
    int i;
    memset(cond, 0, sizeof(Condition));
    snprintf(cond->id, sizeof(cond->id), "%s", id);
    snprintf(cond->name, sizeof(cond->name), "%s", name);
    cond->acuity = acuity;
    cond->weight = weight;
    cond->nsyms = nsyms;
    for (i = 0; i < nsyms; i++) {
        snprintf(cond->syms[i], sizeof(cond->syms[i]), "%s", syms[i]);
    }
}

StatusCode ops_register(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out) {
    int64_t acuity = 0;
    int64_t weight = 0;
    char syms[P418_MAX_SYMS][P418_MAX_SYM_LEN];
    int nsyms = 0;
    Condition cond;
    int risk;
    if (nargs != 5) return ops_fail(out, ST_SYNTAX);
    if (!lex_valid_id(args[0]) || !lex_valid_name(args[1])) {
        return ops_fail(out, ST_SYNTAX);
    }
    if (!lex_decode_bound(args[2], 0, 100, &acuity)) return ops_fail(out, ST_VALUE);
    if (!lex_decode_bound(args[3], 1, 1000, &weight)) return ops_fail(out, ST_VALUE);
    if (!lex_decode_symptoms(args[4], syms, &nsyms)) return ops_fail(out, ST_SYNTAX);
    if (reg_find(reg, args[0]) >= 0) return ops_fail(out, ST_DUPLICATE);
    if (reg_count(reg) >= P418_MAX_RECORDS) return ops_fail(out, ST_LIMIT);
    ops_build(&cond, args[0], args[1], (int)acuity, (int)weight, syms, nsyms);
    jrn_record(jrn, reg);
    reg_add(reg, &cond);
    risk = dom_condition_risk(&cond);
    fprintf(out, "REGISTERED id=%s name=%s acuity=%d weight=%d syms=%d risk=%d band=%s\n",
            cond.id, cond.name, cond.acuity, cond.weight, cond.nsyms, risk,
            dom_condition_band(&cond));
    if (cond.acuity >= 85) {
        fprintf(out, "ALERT id=%s acuity=%d risk=%d\n", cond.id, cond.acuity, risk);
    }
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out) {
    Field fields[P418_MAX_TOKENS];
    int nfields = 0;
    int index;
    int i;
    int previous_acuity;
    StatusCode status;
    Condition updated;
    int risk;
    if (nargs < 2) return ops_fail(out, ST_SYNTAX);
    if (!lex_valid_id(args[0])) return ops_fail(out, ST_SYNTAX);
    index = reg_find(reg, args[0]);
    if (index < 0) return ops_fail(out, ST_NOT_FOUND);
    status = lex_decode_fields(args + 1, nargs - 1, fields, &nfields);
    if (status != ST_OK) return ops_fail(out, status);
    previous_acuity = reg_cat(reg, index)->acuity;
    dom_copy(&updated, reg_cat(reg, index));
    for (i = 0; i < nfields; i++) {
        int64_t value = 0;
        if (strcmp(fields[i].key, "acuity") == 0) {
            if (!lex_decode_bound(fields[i].value, 0, 100, &value)) {
                return ops_fail(out, ST_VALUE);
            }
            updated.acuity = (int)value;
        } else if (strcmp(fields[i].key, "weight") == 0) {
            if (!lex_decode_bound(fields[i].value, 1, 1000, &value)) {
                return ops_fail(out, ST_VALUE);
            }
            updated.weight = (int)value;
        } else {
            char syms[P418_MAX_SYMS][P418_MAX_SYM_LEN];
            int nsyms = 0;
            int s;
            if (!lex_decode_symptoms(fields[i].value, syms, &nsyms)) {
                return ops_fail(out, ST_SYNTAX);
            }
            updated.nsyms = nsyms;
            for (s = 0; s < nsyms; s++) {
                snprintf(updated.syms[s], sizeof(updated.syms[s]), "%s", syms[s]);
            }
        }
    }
    jrn_record(jrn, reg);
    reg_replace(reg, &updated);
    risk = dom_condition_risk(&updated);
    fprintf(out, "UPDATED id=%s acuity=%d weight=%d syms=%d risk=%d band=%s\n",
            updated.id, updated.acuity, updated.weight, updated.nsyms, risk,
            dom_condition_band(&updated));
    if (updated.acuity >= 85 && previous_acuity < 85) {
        fprintf(out, "ALERT id=%s acuity=%d risk=%d\n", updated.id, updated.acuity, risk);
    }
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out) {
    if (nargs != 1) return ops_fail(out, ST_SYNTAX);
    if (!lex_valid_id(args[0])) return ops_fail(out, ST_SYNTAX);
    if (reg_find(reg, args[0]) < 0) return ops_fail(out, ST_NOT_FOUND);
    jrn_record(jrn, reg);
    reg_remove(reg, args[0]);
    fprintf(out, "REMOVED id=%s count=%d\n", args[0], reg_count(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *jrn, char *args[], int nargs, FILE *out) {
    int64_t steps = 0;
    int applied;
    if (nargs != 1) return ops_fail(out, ST_SYNTAX);
    if (!lex_decode_bound(args[0], 1, 1000, &steps)) return ops_fail(out, ST_VALUE);
    if (jrn_depth(jrn) == 0) return ops_fail(out, ST_EMPTY);
    applied = jrn_rollback(jrn, reg, (int)steps);
    fprintf(out, "ROLLBACK applied=%d count=%" PRId64 " seq=%d\n",
            applied, steps, jrn_depth(jrn));
    return ST_OK;
}
