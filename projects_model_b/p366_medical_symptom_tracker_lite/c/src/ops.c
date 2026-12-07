#include "common.h"

static const char *const REQ_LOG[] = {"id", "patient", "symptom", "severity", "duration"};
static const char *const REQ_ID[] = {"id"};
static const char *const OPT_UPDATE[] = {"severity", "duration"};
static const char *const REQ_N[] = {"n"};

StatusCode ops_log(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out)
{
    StatusCode code = lex_require(parsed, REQ_LOG, 5, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    char sid[MAX_NAME_LEN + 1];
    char patient[MAX_NAME_LEN + 1];
    char symptom[MAX_NAME_LEN + 1];
    int64_t severity = 0;
    int64_t duration = 0;
    code = lex_decode_id(lex_field(parsed, "id"), sid);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_name(lex_field(parsed, "patient"), patient);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_name(lex_field(parsed, "symptom"), symptom);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_int(lex_field(parsed, "severity"), SEV_MIN, SEV_MAX, &severity);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_int(lex_field(parsed, "duration"), 0, DUR_MAX, &duration);
    if (code != ST_OK) {
        return code;
    }
    if (reg_has(reg, sid)) {
        return ST_DUP_ID;
    }
    if (reg_full(reg)) {
        return ST_LIMIT;
    }
    DomEntry entry;
    code = dom_make_entry(sid, patient, symptom, severity, duration, &entry);
    if (code != ST_OK) {
        return code;
    }
    jrn_record(journal, "ADD", sid, NULL, -1);
    reg_add(reg, &entry, -1);
    out_add(out, "OK LOG %s %" PRId64 " %" PRId64, sid, severity, duration);
    if (dom_is_high(severity)) {
        out_add(out, "ALERT %s sev=%" PRId64, sid, severity);
    }
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out)
{
    StatusCode code = lex_require(parsed, REQ_ID, 1, OPT_UPDATE, 2);
    if (code != ST_OK) {
        return code;
    }
    char sid[MAX_NAME_LEN + 1];
    code = lex_decode_id(lex_field(parsed, "id"), sid);
    if (code != ST_OK) {
        return code;
    }
    if (!lex_has(parsed, "severity") && !lex_has(parsed, "duration")) {
        return ST_SYNTAX;
    }
    DomEntry *found = reg_find(reg, sid);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    DomEntry prior = *found;
    int64_t severity = prior.severity;
    int64_t duration = prior.duration;
    if (lex_has(parsed, "severity")) {
        code = lex_decode_int(lex_field(parsed, "severity"), SEV_MIN, SEV_MAX, &severity);
        if (code != ST_OK) {
            return code;
        }
    }
    if (lex_has(parsed, "duration")) {
        code = lex_decode_int(lex_field(parsed, "duration"), 0, DUR_MAX, &duration);
        if (code != ST_OK) {
            return code;
        }
    }
    DomEntry updated;
    code = dom_make_entry(prior.sid, prior.patient, prior.symptom, severity, duration, &updated);
    if (code != ST_OK) {
        return code;
    }
    updated.rev = prior.rev + 1;
    int64_t seq = reg_seq(reg, sid);
    jrn_record(journal, "UPDATE", sid, &prior, seq);
    reg_replace(reg, &updated, seq);
    out_add(out, "OK UPDATE %s %" PRId64 " %" PRId64 " %" PRId64,
            sid, severity, duration, updated.rev);
    if (dom_is_high(severity)) {
        out_add(out, "ALERT %s sev=%" PRId64, sid, severity);
    }
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out)
{
    StatusCode code = lex_require(parsed, REQ_ID, 1, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    char sid[MAX_NAME_LEN + 1];
    code = lex_decode_id(lex_field(parsed, "id"), sid);
    if (code != ST_OK) {
        return code;
    }
    DomEntry *found = reg_find(reg, sid);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    DomEntry prior = *found;
    jrn_record(journal, "REMOVE", sid, &prior, reg_seq(reg, sid));
    reg_remove(reg, sid);
    out_add(out, "OK REMOVE %s", sid);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const LexParsed *parsed, LineBuf *out)
{
    StatusCode code = lex_require(parsed, REQ_N, 1, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    int64_t count = 0;
    code = lex_decode_int(lex_field(parsed, "n"), 1, MAX_HISTORY, &count);
    if (code != ST_OK) {
        return code;
    }
    if (jrn_size(journal) == 0) {
        return ST_EMPTY;
    }
    int64_t applied = jrn_rollback(journal, reg, count);
    out_add(out, "OK ROLLBACK %" PRId64, applied);
    return ST_OK;
}
