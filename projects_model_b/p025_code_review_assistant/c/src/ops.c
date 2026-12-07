#include "common.h"

static const char *const REG_KEYS[] = {"file", "lang", "loc", NULL};
static const char *const RAISE_KEYS[] = {"issue", "file", "rule", "severity", "line", NULL};
static const char *const AMEND_KEYS[] = {"issue", "severity", "line", NULL};
static const char *const REMOVE_KEYS[] = {"issue", NULL};
static const char *const ROLLBACK_KEYS[] = {"rev", NULL};

StatusCode ops_register(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, REG_KEYS);
    if (status != ST_OK) return status;
    const char *file = lex_get(args, "file");
    const char *lang = lex_get(args, "lang");
    const char *loc = lex_get(args, "loc");
    if (file == NULL || lang == NULL || loc == NULL) return ST_BAD_ARG;
    FileRec record;
    status = dom_file(file, lang, loc, &record);
    if (status != ST_OK) return status;
    status = reg_add_file(&engine->registry, &record);
    if (status != ST_OK) return status;
    status = jrn_commit(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK REGISTER file=%s open=0 risk=0 rev=%" PRId64 "\n", record.id, engine->journal.revision);
    return ST_OK;
}

StatusCode ops_raise(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, RAISE_KEYS);
    if (status != ST_OK) return status;
    const char *file_id = lex_get(args, "file");
    const char *issue_id = lex_get(args, "issue");
    const char *rule = lex_get(args, "rule");
    const char *severity = lex_get(args, "severity");
    const char *line = lex_get(args, "line");
    if (file_id == NULL || issue_id == NULL || rule == NULL || severity == NULL || line == NULL) return ST_BAD_ARG;
    FileRec *source = reg_file(&engine->registry, file_id);
    if (source == NULL) return ST_NOT_FOUND;
    IssueRec record;
    status = dom_issue(issue_id, file_id, rule, severity, line, source->loc, &record);
    if (status != ST_OK) return status;
    status = reg_add_issue(&engine->registry, &record);
    if (status != ST_OK) return status;
    status = jrn_commit(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK RAISE issue=%s file=%s weight=%d rev=%" PRId64 "\n", record.id, file_id, dom_weight(record.severity), engine->journal.revision);
    return ST_OK;
}

StatusCode ops_amend(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, AMEND_KEYS);
    if (status != ST_OK) return status;
    const char *issue_id = lex_get(args, "issue");
    if (issue_id == NULL || (!lex_has(args, "severity") && !lex_has(args, "line"))) return ST_BAD_ARG;
    IssueRec *record = reg_issue(&engine->registry, issue_id);
    if (record == NULL) return ST_NOT_FOUND;
    FileRec *source = reg_file(&engine->registry, record->file_id);
    if (source == NULL) return ST_NOT_FOUND;
    if (lex_has(args, "severity")) {
        const char *severity = lex_get(args, "severity");
        status = dom_severity(severity);
        if (status != ST_OK) return status;
        strcpy(record->severity, severity);
    }
    if (lex_has(args, "line")) {
        int64_t number = 0;
        status = dom_line(lex_get(args, "line"), source->loc, &number);
        if (status != ST_OK) return status;
        record->line = number;
    }
    status = jrn_commit(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK AMEND issue=%s severity=%s line=%" PRId64 " rev=%" PRId64 "\n", issue_id, record->severity, record->line, engine->journal.revision);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, REMOVE_KEYS);
    if (status != ST_OK) return status;
    const char *issue_id = lex_get(args, "issue");
    if (issue_id == NULL) return ST_BAD_ARG;
    status = reg_drop_issue(&engine->registry, issue_id);
    if (status != ST_OK) return status;
    status = jrn_commit(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK REMOVE issue=%s rev=%" PRId64 "\n", issue_id, engine->journal.revision);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args) {
    StatusCode status = lex_only(args, ROLLBACK_KEYS);
    if (status != ST_OK) return status;
    const char *rev = lex_get(args, "rev");
    if (rev == NULL) return ST_BAD_ARG;
    int64_t target = 0;
    status = lex_int(rev, 0, 1000000, &target);
    if (status != ST_OK) return status;
    Registry restored;
    status = jrn_restore(&engine->journal, target, &restored);
    if (status != ST_OK) return status;
    engine->registry = restored;
    status = jrn_commit(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK target=%" PRId64 " rev=%" PRId64 "\n", target, engine->journal.revision);
    return ST_OK;
}
