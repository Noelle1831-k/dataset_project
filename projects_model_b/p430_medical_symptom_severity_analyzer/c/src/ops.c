#include "common.h"
static void print_args_error(void) { printf("ERR ARG\n"); }
void ops_log(Operations *ops, char **args, int count) {
    if (count != 4) { printf("ERR SYNTAX\n"); return; }
    Record record;
    int64_t severity = 0, day = 0;
    if (!lex_id(args[0], record.rid) || !lex_word(args[1], record.symptom) ||
        !lex_int(args[2], MIN_SEVERITY, MAX_SEVERITY, &severity) ||
        !lex_int(args[3], DAY_MIN, DAY_MAX, &day)) { print_args_error(); return; }
    if (reg_get(ops->reg, record.rid) != NULL) { printf("ERR DUP\n"); return; }
    record.severity = severity; record.day = day; record.revisions = 1;
    if (reg_add(ops->reg, &record) != ST_OK) { printf("ERR STATE\n"); return; }
    jrn_record(ops->jrn, 1, record.rid, NULL);
    printf("OK LOG id=%s count=%d\n", record.rid, reg_count(ops->reg));
}
void ops_update(Operations *ops, char **args, int count) {
    if (count != 2) { printf("ERR SYNTAX\n"); return; }
    char rid[FIELD_MAX + 1]; int64_t severity = 0;
    if (!lex_id(args[0], rid) || !lex_int(args[1], MIN_SEVERITY, MAX_SEVERITY, &severity)) { print_args_error(); return; }
    Record *record = reg_get(ops->reg, rid);
    if (record == NULL) { printf("ERR NOT_FOUND\n"); return; }
    jrn_record(ops->jrn, 2, rid, record);
    dom_adjust(record, severity);
    printf("OK UPDATE id=%s severity=%" PRId64 " revisions=%" PRId64 "\n", rid, severity, record->revisions);
}
void ops_remove(Operations *ops, char **args, int count) {
    if (count != 1) { printf("ERR SYNTAX\n"); return; }
    char rid[FIELD_MAX + 1];
    if (!lex_id(args[0], rid)) { print_args_error(); return; }
    Record *record = reg_get(ops->reg, rid);
    if (record == NULL) { printf("ERR NOT_FOUND\n"); return; }
    jrn_record(ops->jrn, 3, rid, record);
    reg_remove(ops->reg, rid);
    printf("OK REMOVE id=%s count=%d\n", rid, reg_count(ops->reg));
}
void ops_inspect(Operations *ops, char **args, int count) {
    if (count != 1) { printf("ERR SYNTAX\n"); return; }
    char rid[FIELD_MAX + 1];
    if (!lex_id(args[0], rid)) { print_args_error(); return; }
    Record *record = reg_get(ops->reg, rid);
    if (record == NULL) { printf("ERR NOT_FOUND\n"); return; }
    printf("OK INSPECT id=%s symptom=%s severity=%" PRId64 " day=%" PRId64 " revisions=%" PRId64 "\n",
           record->rid, record->symptom, record->severity, record->day, record->revisions);
}
void ops_rollback(Operations *ops, char **args, int count) {
    if (count != 1) { printf("ERR SYNTAX\n"); return; }
    int64_t steps = 0;
    if (!lex_int(args[0], 1, JOURNAL_STEPS_MAX, &steps)) { print_args_error(); return; }
    int64_t undone = jrn_undo(ops->jrn, ops->reg, steps);
    printf("OK ROLLBACK undone=%" PRId64 " count=%d\n", undone, reg_count(ops->reg));
}
