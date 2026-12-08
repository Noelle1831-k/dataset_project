#include "common.h"

static const char *const DEFINE_KEYS[] = {"suite", "kind", "cases", "coverage"};
static const char *const UPDATE_KEYS[] = {"suite", "cases", "coverage"};
static const char *const REMOVE_KEYS[] = {"suite"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

StatusCode ops_define(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out) {
    StatusCode status = lex_require_exact(parsed, DEFINE_KEYS, 4);
    if (status != ST_OK) return status;
    char sid[17];
    status = lex_id(lex_get(parsed, "suite"), sid);
    if (status != ST_OK) return status;
    if (reg_has(reg, sid)) return ST_BAD_ARG;
    int64_t cases = 0;
    int64_t coverage = 0;
    status = lex_int(lex_get(parsed, "cases"), 1, 100000, &cases);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(parsed, "coverage"), 0, 10000, &coverage);
    if (status != ST_OK) return status;
    Suite suite;
    status = dom_build(&suite, sid, lex_get(parsed, "kind"), cases, coverage);
    if (status != ST_OK) return status;
    jrn_record(journal, reg, "DEFINE");
    reg_add(reg, &suite);
    char line[96];
    snprintf(line, sizeof(line), "OK DEFINE %s total=%zu", sid, reg_count(reg));
    lb_add(out, "%s", line);
    return ST_OK;
}

StatusCode ops_update(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out) {
    StatusCode status = lex_require_subset(parsed, UPDATE_KEYS, 3);
    if (status != ST_OK) return status;
    if (lex_get(parsed, "suite") == NULL || parsed->field_count == 1) return ST_SYNTAX;
    char sid[17];
    status = lex_id(lex_get(parsed, "suite"), sid);
    if (status != ST_OK) return status;
    const Suite *found = reg_find(reg, sid);
    if (found == NULL) return ST_NOT_FOUND;
    int64_t cases_value = 0;
    int64_t coverage_value = 0;
    bool has_cases = lex_get(parsed, "cases") != NULL;
    bool has_coverage = lex_get(parsed, "coverage") != NULL;
    if (has_cases) {
        status = lex_int(lex_get(parsed, "cases"), 1, 100000, &cases_value);
        if (status != ST_OK) return status;
    }
    if (has_coverage) {
        status = lex_int(lex_get(parsed, "coverage"), 0, 10000, &coverage_value);
        if (status != ST_OK) return status;
    }
    jrn_record(journal, reg, "UPDATE");
    Suite *suite = (Suite *)reg_find(reg, sid);
    dom_update(suite, has_cases ? &cases_value : NULL, has_coverage ? &coverage_value : NULL);
    char line[112];
    snprintf(line, sizeof(line), "OK UPDATE %s cases=%" PRId64 " coverage=%" PRId64,
             sid, suite->cases, suite->coverage);
    lb_add(out, "%s", line);
    return ST_OK;
}

StatusCode ops_remove(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out) {
    StatusCode status = lex_require_exact(parsed, REMOVE_KEYS, 1);
    if (status != ST_OK) return status;
    char sid[17];
    status = lex_id(lex_get(parsed, "suite"), sid);
    if (status != ST_OK) return status;
    if (!reg_has(reg, sid)) return ST_NOT_FOUND;
    jrn_record(journal, reg, "REMOVE");
    reg_remove(reg, sid);
    char line[96];
    snprintf(line, sizeof(line), "OK REMOVE %s total=%zu", sid, reg_count(reg));
    lb_add(out, "%s", line);
    return ST_OK;
}

StatusCode ops_rollback(const Parsed *parsed, Registry *reg, Journal *journal, LineBuf *out) {
    StatusCode status = lex_require_exact(parsed, ROLLBACK_KEYS, 1);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    status = lex_int(lex_get(parsed, "steps"), 1, 64, &steps);
    if (status != ST_OK) return status;
    if (jrn_empty(journal)) return ST_EMPTY;
    Suite *rows = NULL;
    size_t count = 0;
    size_t actual = jrn_rewind(journal, (size_t)steps, &rows, &count);
    reg_replace(reg, rows, count, count);
    char line[96];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%zu total=%zu", actual, reg_count(reg));
    lb_add(out, "%s", line);
    return ST_OK;
}
