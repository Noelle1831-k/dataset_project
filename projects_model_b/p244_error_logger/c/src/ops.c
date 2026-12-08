#include "common.h"

static const char *const REG_ALLOWED[] = {"id", "project", "module", "severity", "occurrences", "msg"};
static const char *const REG_REQUIRED[] = {"id", "project", "module", "severity"};
static const char *const UPD_ALLOWED[] = {"id", "severity", "occurrences", "msg"};
static const char *const ID_REQUIRED[] = {"id"};
static const char *const STEP_ALLOWED[] = {"steps"};
static const char *const STEP_REQUIRED[] = {"steps"};

static StatusCode ops_severity(const Parsed *parsed, char *out, size_t cap) {
    const char *value = lex_value(parsed, "severity");
    StatusCode status;
    if (value == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_decode_name(value, 10, out, cap);
    if (status != ST_OK) {
        return status;
    }
    return dom_valid_severity(out) ? ST_OK : ST_BAD_ARG;
}

static StatusCode ops_snapshot(Journal *journal, const Registry *registry, Snapshot *snapshot) {
    StatusCode status;
    *snapshot = reg_snapshot(registry, &status);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(journal, *snapshot);
    if (status != ST_OK) {
        reg_snapshot_free(snapshot);
    }
    return status;
}

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                        OpsResult *result) {
    char id[LOG_ID_LEN];
    char project[LOG_NAME_LEN];
    char module[LOG_NAME_LEN];
    char severity[LOG_SEV_LEN];
    char message[LOG_MSG_LEN];
    int64_t occurrences = 1;
    int64_t tick;
    StatusCode status;
    Snapshot snapshot;
    ErrorRecord record;
    status = lex_validate(parsed, REG_ALLOWED, 6, REG_REQUIRED, 4);
    if (status != ST_OK) return status;
    status = lex_decode_name(lex_value(parsed, "id"), 16, id, sizeof(id));
    if (status != ST_OK) return status;
    status = lex_decode_name(lex_value(parsed, "project"), 20, project, sizeof(project));
    if (status != ST_OK) return status;
    status = lex_decode_name(lex_value(parsed, "module"), 20, module, sizeof(module));
    if (status != ST_OK) return status;
    status = ops_severity(parsed, severity, sizeof(severity));
    if (status != ST_OK) return status;
    if (lex_value(parsed, "occurrences") != NULL) {
        status = lex_decode_int(lex_value(parsed, "occurrences"), 1, 1000, &occurrences);
        if (status != ST_OK) return status;
    }
    if (lex_value(parsed, "msg") != NULL) {
        status = lex_decode_message(lex_value(parsed, "msg"), message, sizeof(message));
    } else {
        snprintf(message, sizeof(message), "%s", "UNSPECIFIED");
    }
    if (status != ST_OK) return status;
    if (reg_has(registry, id)) return ST_DUPLICATE;
    if (reg_count(registry) >= LOG_MAX_RECORDS) return ST_RANGE;
    status = ops_snapshot(journal, registry, &snapshot);
    if (status != ST_OK) return status;
    tick = reg_bump_tick(registry);
    dom_make_record(&record, id, project, module, severity, occurrences, message, tick);
    status = reg_add(registry, &record);
    if (status != ST_OK) return status;
    snprintf(result->line, sizeof(result->line),
             "OK REGISTERED id=%s tick=%" PRId64 " score=%" PRId64,
             id, tick, dom_risk_score(&record, tick));
    result->status = ST_OK;
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Parsed *parsed,
                      OpsResult *result) {
    char id[LOG_ID_LEN];
    char severity[LOG_SEV_LEN];
    char message[LOG_MSG_LEN];
    int64_t occurrences = 0;
    int64_t tick;
    bool has_severity = lex_value(parsed, "severity") != NULL;
    bool has_occurrences = lex_value(parsed, "occurrences") != NULL;
    bool has_msg = lex_value(parsed, "msg") != NULL;
    StatusCode status;
    Snapshot snapshot;
    ErrorRecord *record;
    status = lex_validate(parsed, UPD_ALLOWED, 4, ID_REQUIRED, 1);
    if (status != ST_OK) return status;
    if (!has_severity && !has_occurrences && !has_msg) return ST_BAD_ARG;
    status = lex_decode_name(lex_value(parsed, "id"), 16, id, sizeof(id));
    if (status != ST_OK) return status;
    record = reg_get(registry, id);
    if (record == NULL) return ST_NOT_FOUND;
    if (has_severity) {
        status = ops_severity(parsed, severity, sizeof(severity));
        if (status != ST_OK) return status;
    }
    if (has_occurrences) {
        status = lex_decode_int(lex_value(parsed, "occurrences"), 1, 1000, &occurrences);
        if (status != ST_OK) return status;
    }
    if (has_msg) {
        status = lex_decode_message(lex_value(parsed, "msg"), message, sizeof(message));
        if (status != ST_OK) return status;
    }
    status = ops_snapshot(journal, registry, &snapshot);
    if (status != ST_OK) return status;
    tick = reg_bump_tick(registry);
    if (has_severity) snprintf(record->severity, sizeof(record->severity), "%s", severity);
    if (has_occurrences) record->occurrences = occurrences;
    if (has_msg) snprintf(record->msg, sizeof(record->msg), "%s", message);
    record->updated = tick;
    snprintf(result->line, sizeof(result->line),
             "OK UPDATED id=%s tick=%" PRId64 " score=%" PRId64,
             id, tick, dom_risk_score(record, tick));
    result->status = ST_OK;
    return ST_OK;
}

StatusCode ops_resolve(Registry *registry, Journal *journal, const Parsed *parsed,
                       OpsResult *result) {
    char id[LOG_ID_LEN];
    int64_t tick;
    StatusCode status;
    Snapshot snapshot;
    ErrorRecord *record;
    status = lex_validate(parsed, ID_REQUIRED, 1, ID_REQUIRED, 1);
    if (status != ST_OK) return status;
    status = lex_decode_name(lex_value(parsed, "id"), 16, id, sizeof(id));
    if (status != ST_OK) return status;
    record = reg_get(registry, id);
    if (record == NULL) return ST_NOT_FOUND;
    if (strcmp(record->status, "RESOLVED") == 0) return ST_STATE;
    status = ops_snapshot(journal, registry, &snapshot);
    if (status != ST_OK) return status;
    tick = reg_bump_tick(registry);
    snprintf(record->status, sizeof(record->status), "%s", "RESOLVED");
    record->updated = tick;
    snprintf(result->line, sizeof(result->line), "OK RESOLVED id=%s tick=%" PRId64, id, tick);
    result->status = ST_OK;
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed,
                        OpsResult *result) {
    int64_t steps;
    StatusCode status;
    Snapshot snapshot;
    status = lex_validate(parsed, STEP_ALLOWED, 1, STEP_REQUIRED, 1);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_value(parsed, "steps"), 1, 1000, &steps);
    if (status != ST_OK) return status;
    if (jrn_empty(journal)) return ST_EMPTY;
    status = jrn_rewind(journal, steps, &snapshot);
    if (status != ST_OK) return status;
    reg_restore(registry, &snapshot);
    reg_snapshot_free(&snapshot);
    snprintf(result->line, sizeof(result->line),
             "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64 " records=%d",
             steps, reg_tick(registry), reg_count(registry));
    result->status = ST_OK;
    return ST_OK;
}
