#include "common.h"

StatusCode ops_register(Engine *eng, char *tokens[], int ntok, const char **err) {
    int64_t rid;
    int64_t cents;
    int64_t day;
    char category[CAT_MAX];
    Expense rec;
    Snapshot snap;
    if (lex_arity(ntok, 5, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID", &rid, err) != ST_OK) return ST_BAD_ARG;
    if (lex_category(tokens[2], category, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT", &cents, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY", &day, err) != ST_OK) return ST_BAD_ARG;
    if (reg_has(eng->reg, rid)) {
        *err = "DUP_ID";
        return ST_BAD_ARG;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_push(eng->jrn, &snap);
    dom_make(rid, category, cents, day, &rec);
    if (reg_insert(eng->reg, &rec, err) != ST_OK) {
        jrn_pop(eng->jrn);
        return ST_BAD_ARG;
    }
    printf("OK REGISTERED id=%" PRId64 " category=%s cents=%" PRId64 " day=%" PRId64 " count=%d\n",
           rid, category, cents, day, eng->reg->n_records);
    return ST_OK;
}

StatusCode ops_update(Engine *eng, char *tokens[], int ntok, const char **err) {
    int64_t rid;
    int64_t cents;
    int64_t day;
    char category[CAT_MAX];
    Expense rec;
    Snapshot snap;
    if (lex_arity(ntok, 5, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID", &rid, err) != ST_OK) return ST_BAD_ARG;
    if (lex_category(tokens[2], category, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[3], 0, AMOUNT_MAX, "BAD_AMOUNT", &cents, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[4], DAY_MIN, DAY_MAX, "BAD_DAY", &day, err) != ST_OK) return ST_BAD_ARG;
    if (!reg_has(eng->reg, rid)) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_push(eng->jrn, &snap);
    dom_make(rid, category, cents, day, &rec);
    reg_replace(eng->reg, rid, &rec, err);
    printf("OK UPDATED id=%" PRId64 " category=%s cents=%" PRId64 " day=%" PRId64 " count=%d\n",
           rid, category, cents, day, eng->reg->n_records);
    return ST_OK;
}

StatusCode ops_remove(Engine *eng, char *tokens[], int ntok, const char **err) {
    int64_t rid;
    Snapshot snap;
    if (lex_arity(ntok, 2, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[1], ID_MIN, ID_MAX, "BAD_ID", &rid, err) != ST_OK) return ST_BAD_ARG;
    if (!reg_has(eng->reg, rid)) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    reg_snapshot(eng->reg, &snap);
    jrn_push(eng->jrn, &snap);
    reg_remove(eng->reg, rid);
    printf("OK REMOVED id=%" PRId64 " count=%d\n", rid, eng->reg->n_records);
    return ST_OK;
}

StatusCode ops_budget(Engine *eng, char *tokens[], int ntok, const char **err) {
    int64_t cents;
    char category[CAT_MAX];
    Snapshot snap;
    if (lex_arity(ntok, 3, err) != ST_OK) return ST_BAD_ARG;
    if (lex_category(tokens[1], category, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[2], 0, AMOUNT_MAX, "BAD_AMOUNT", &cents, err) != ST_OK) return ST_BAD_ARG;
    reg_snapshot(eng->reg, &snap);
    jrn_push(eng->jrn, &snap);
    if (reg_set_budget(eng->reg, category, cents, err) != ST_OK) {
        jrn_pop(eng->jrn);
        return ST_BAD_ARG;
    }
    printf("OK BUDGET category=%s cents=%" PRId64 "\n", category, cents);
    return ST_OK;
}

StatusCode ops_rollback(Engine *eng, char *tokens[], int ntok, const char **err) {
    int64_t n;
    const Snapshot *snap;
    if (lex_arity(ntok, 2, err) != ST_OK) return ST_BAD_ARG;
    if (lex_int(tokens[1], 1, MAX_JOURNAL, "JOURNAL_RANGE", &n, err) != ST_OK) return ST_BAD_ARG;
    snap = jrn_rollback(eng->jrn, (int)n);
    if (snap == NULL) {
        *err = "EMPTY";
        return ST_EMPTY;
    }
    reg_restore(eng->reg, snap);
    printf("OK ROLLBACK applied=%" PRId64 " journal=%d\n", n, jrn_size(eng->jrn));
    return ST_OK;
}

void ops_policy_print(const char *category, int64_t spent, int64_t budget) {
    int64_t util = dom_utilization(spent, budget);
    const char *level = dom_alert_level(util);
    printf("CATEGORY name=%s spent=%" PRId64 " budget=%" PRId64 " util=%" PRId64 " status=%s\n",
           category, spent, budget, util, dom_status_for(spent, budget));
    if (level != NULL) {
        printf("ALERT category=%s level=%s util=%" PRId64 "\n", category, level, util);
    }
}
