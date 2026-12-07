#include "common.h"

static OpResult ops_fail(StatusCode code)
{
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.status = code;
    return result;
}

static OpResult ops_success(const char *line)
{
    OpResult result;
    memset(&result, 0, sizeof(result));
    result.status = ST_OK;
    snprintf(result.line, sizeof(result.line), "%s", line);
    return result;
}

OpResult ops_register(Registry *registry, JournalLog *journal, const LineInput *line)
{
    static const char *const allowed[] = {
        "id", "kind", "criticality", "exposure", "threat", NULL
    };
    static const char *const required[] = {
        "id", "kind", "criticality", "exposure", NULL
    };
    char asset_id[ID_MAX];
    char kind[KIND_MAX];
    int64_t criticality;
    int64_t exposure;
    int64_t threat;
    Asset asset;
    char status[STATUS_MAX];
    StatusCode code;
    char output[256];
    code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_require_keys(line, required);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_id(lex_value(line, "id"), asset_id);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = dom_normalize_kind(lex_value(line, "kind"), kind);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_bounded(line, "criticality", 1, 5, false, 0, &criticality);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_bounded(line, "exposure", 0, 10000, false, 0, &exposure);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_bounded(line, "threat", 0, 100, true, 0, &threat);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    if (reg_contains(registry, asset_id)) {
        return ops_fail(ST_DUP);
    }
    code = dom_build_asset(asset_id, kind, criticality, exposure, threat, &asset);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    if (!jrn_record(journal, "REGISTER", asset_id, false, NULL)) {
        return ops_fail(ST_INTERNAL);
    }
    if (reg_put(registry, &asset) < 0) {
        return ops_fail(ST_INTERNAL);
    }
    dom_status_of(&asset, status);
    snprintf(output, sizeof(output),
             "REGISTERED id=%s risk=%" PRId64 " status=%s alerts=%d",
             asset_id, dom_risk(&asset), status, met_alert_count(registry));
    return ops_success(output);
}

OpResult ops_update(Registry *registry, JournalLog *journal, const LineInput *line)
{
    static const char *const allowed[] = {
        "id", "kind", "criticality", "exposure", "threat", NULL
    };
    static const char *const required[] = {"id", NULL};
    char asset_id[ID_MAX];
    char status[STATUS_MAX];
    Asset next;
    const Asset *current;
    StatusCode code;
    bool mutating;
    char output[256];
    code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_require_keys(line, required);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    mutating = lex_has_key(line, "kind") || lex_has_key(line, "criticality") ||
               lex_has_key(line, "exposure") || lex_has_key(line, "threat");
    if (!mutating) {
        return ops_fail(ST_ARG);
    }
    code = lex_parse_id(lex_value(line, "id"), asset_id);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    current = reg_get(registry, asset_id);
    if (current == NULL) {
        return ops_fail(ST_NOTFOUND);
    }
    next = *current;
    if (lex_has_key(line, "kind")) {
        code = dom_normalize_kind(lex_value(line, "kind"), next.kind);
        if (code != ST_OK) {
            return ops_fail(code);
        }
    }
    if (lex_has_key(line, "criticality")) {
        code = lex_parse_bounded(line, "criticality", 1, 5, false, 0, &next.criticality);
        if (code != ST_OK) {
            return ops_fail(code);
        }
    }
    if (lex_has_key(line, "exposure")) {
        code = lex_parse_bounded(line, "exposure", 0, 10000, false, 0, &next.exposure);
        if (code != ST_OK) {
            return ops_fail(code);
        }
    }
    if (lex_has_key(line, "threat")) {
        code = lex_parse_bounded(line, "threat", 0, 100, false, 0, &next.threat);
        if (code != ST_OK) {
            return ops_fail(code);
        }
    }
    if (!dom_invariant_ok(&next)) {
        return ops_fail(ST_VALUE);
    }
    if (!jrn_record(journal, "UPDATE", asset_id, true, current)) {
        return ops_fail(ST_INTERNAL);
    }
    if (reg_put(registry, &next) < 0) {
        return ops_fail(ST_INTERNAL);
    }
    dom_status_of(&next, status);
    snprintf(output, sizeof(output),
             "UPDATED id=%s risk=%" PRId64 " status=%s alerts=%d",
             asset_id, dom_risk(&next), status, met_alert_count(registry));
    return ops_success(output);
}

OpResult ops_remove(Registry *registry, JournalLog *journal, const LineInput *line)
{
    static const char *const allowed[] = {"id", NULL};
    static const char *const required[] = {"id", NULL};
    char asset_id[ID_MAX];
    const Asset *current;
    StatusCode code;
    char output[256];
    code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_require_keys(line, required);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_id(lex_value(line, "id"), asset_id);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    current = reg_get(registry, asset_id);
    if (current == NULL) {
        return ops_fail(ST_NOTFOUND);
    }
    if (!jrn_record(journal, "REMOVE", asset_id, true, current)) {
        return ops_fail(ST_INTERNAL);
    }
    reg_remove(registry, asset_id);
    snprintf(output, sizeof(output), "REMOVED id=%s alerts=%d",
             asset_id, met_alert_count(registry));
    return ops_success(output);
}

OpResult ops_rollback(Registry *registry, JournalLog *journal, const LineInput *line)
{
    static const char *const allowed[] = {"n", NULL};
    JournalEntry entry;
    int64_t steps;
    int64_t replayed = 0;
    StatusCode code;
    char output[256];
    code = lex_reject_unknown(line, allowed);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    code = lex_parse_bounded(line, "n", 1, 1000000, true, 1, &steps);
    if (code != ST_OK) {
        return ops_fail(code);
    }
    if (jrn_empty(journal)) {
        return ops_fail(ST_EMPTY);
    }
    while (replayed < steps && jrn_pop(journal, &entry)) {
        if (entry.has_before) {
            reg_put(registry, &entry.before);
        } else {
            reg_remove(registry, entry.asset_id);
        }
        replayed += 1;
    }
    snprintf(output, sizeof(output), "ROLLED_BACK n=%" PRId64 " remaining=%d",
             replayed, jrn_size(journal));
    return ops_success(output);
}
