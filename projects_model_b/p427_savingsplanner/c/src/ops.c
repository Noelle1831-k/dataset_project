#include "common.h"

static const char *INCOME_KEYS[] = {"id", "amount", "category"};
static const char *GOAL_KEYS[] = {"id", "target", "due"};
static const char *FUND_KEYS[] = {"id", "amount"};
static const char *REPORT_KEYS[] = {"id", "scope"};
static const char *BOARD_KEYS[] = {"sort", "top", "status", "min_bp"};
static const char *ROLLBACK_KEYS[] = {"n"};

StatusCode ops_init(OpsEngine *eng)
{
    reg_init(&eng->reg);
    eng->journal = jrn_create(JRN_CAPACITY);
    if (eng->journal == NULL) {
        return ST_RANGE;
    }
    return ST_OK;
}

void ops_free(OpsEngine *eng)
{
    jrn_free(eng->journal);
    eng->journal = NULL;
}

static StatusCode apply_income(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, INCOME_KEYS, 3)) {
        return ST_SYNTAX;
    }
    char txn_id[MAX_ID_LEN + 1];
    StatusCode status = lex_need_str(line, "id", txn_id, sizeof(txn_id));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_id(txn_id);
    if (status != ST_OK) {
        return status;
    }
    int64_t amount = 0;
    status = lex_need_int(line, "amount", &amount);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_amount(amount, false);
    if (status != ST_OK) {
        return status;
    }
    char category[MAX_CATEGORY_LEN + 1];
    status = lex_need_str(line, "category", category, sizeof(category));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_category(category);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has_txn(&eng->reg, txn_id)) {
        return ST_DUP;
    }
    status = reg_check_txn_slot(&eng->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_check_category_slot(&eng->reg, category);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_capture(eng->journal, &eng->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_txn(&eng->reg, txn_id, amount, category, "INCOME");
    if (status != ST_OK) {
        return status;
    }
    met_income(txn_id, amount, eng->reg.income_cents, reg_net(&eng->reg));
    return ST_OK;
}

static StatusCode apply_expense(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, INCOME_KEYS, 3)) {
        return ST_SYNTAX;
    }
    char txn_id[MAX_ID_LEN + 1];
    StatusCode status = lex_need_str(line, "id", txn_id, sizeof(txn_id));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_id(txn_id);
    if (status != ST_OK) {
        return status;
    }
    int64_t amount = 0;
    status = lex_need_int(line, "amount", &amount);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_amount(amount, false);
    if (status != ST_OK) {
        return status;
    }
    char category[MAX_CATEGORY_LEN + 1];
    status = lex_need_str(line, "category", category, sizeof(category));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_category(category);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has_txn(&eng->reg, txn_id)) {
        return ST_DUP;
    }
    status = reg_check_txn_slot(&eng->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_check_category_slot(&eng->reg, category);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_capture(eng->journal, &eng->reg);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_txn(&eng->reg, txn_id, amount, category, "EXPENSE");
    if (status != ST_OK) {
        return status;
    }
    met_expense(txn_id, amount, eng->reg.expense_cents, reg_net(&eng->reg));
    return ST_OK;
}

static StatusCode apply_goal(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, GOAL_KEYS, 3)) {
        return ST_SYNTAX;
    }
    char goal_id[MAX_ID_LEN + 1];
    StatusCode status = lex_need_str(line, "id", goal_id, sizeof(goal_id));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_id(goal_id);
    if (status != ST_OK) {
        return status;
    }
    int64_t target = 0;
    status = lex_need_int(line, "target", &target);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_target(target);
    if (status != ST_OK) {
        return status;
    }
    int64_t due = 0;
    status = lex_need_int(line, "due", &due);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_due(due);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find_goal(&eng->reg, goal_id) >= 0) {
        return ST_DUP;
    }
    status = reg_check_goal_slot(&eng->reg);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_capture(eng->journal, &eng->reg);
    if (status != ST_OK) {
        return status;
    }
    int index = 0;
    status = reg_add_goal(&eng->reg, goal_id, target, due, &index);
    if (status != ST_OK) {
        return status;
    }
    met_goal(&eng->reg.goals[index]);
    return ST_OK;
}

static StatusCode apply_fund(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, FUND_KEYS, 2)) {
        return ST_SYNTAX;
    }
    char goal_id[MAX_ID_LEN + 1];
    StatusCode status = lex_need_str(line, "id", goal_id, sizeof(goal_id));
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_id(goal_id);
    if (status != ST_OK) {
        return status;
    }
    int index = reg_find_goal(&eng->reg, goal_id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    int64_t amount = 0;
    status = lex_need_int(line, "amount", &amount);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_amount(amount, false);
    if (status != ST_OK) {
        return status;
    }
    DomGoal *goal = &eng->reg.goals[index];
    int64_t before = dom_scale_bp(goal->funded_cents, goal->target_cents);
    status = jrn_capture(eng->journal, &eng->reg);
    if (status != ST_OK) {
        return status;
    }
    goal->funded_cents += amount;
    int64_t after = dom_scale_bp(goal->funded_cents, goal->target_cents);
    met_fund(goal, amount);
    if (before < ALERT_LOW && ALERT_LOW <= after) {
        met_alert(goal_id, ALERT_LOW);
    }
    if (before < ALERT_HIGH && ALERT_HIGH <= after) {
        met_alert(goal_id, ALERT_HIGH);
    }
    return ST_OK;
}

static StatusCode apply_report(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, REPORT_KEYS, 2)) {
        return ST_SYNTAX;
    }
    char goal_id[MAX_ID_LEN + 1];
    bool has_id = false;
    StatusCode status = lex_opt_str(line, "id", goal_id, sizeof(goal_id), &has_id);
    if (status != ST_OK) {
        return status;
    }
    char scope[32];
    bool has_scope = false;
    status = lex_opt_str(line, "scope", scope, sizeof(scope), &has_scope);
    if (status != ST_OK) {
        return status;
    }
    if (has_id && has_scope) {
        return ST_SYNTAX;
    }
    if (has_id) {
        status = dom_validate_id(goal_id);
        if (status != ST_OK) {
            return status;
        }
        int index = reg_find_goal(&eng->reg, goal_id);
        if (index < 0) {
            return ST_NOT_FOUND;
        }
        met_report(&eng->reg.goals[index]);
        return ST_OK;
    }
    if (!has_scope) {
        return ST_SYNTAX;
    }
    if (strcmp(scope, "all") != 0 && strcmp(scope, "goals") != 0) {
        return ST_RANGE;
    }
    met_summary(&eng->reg);
    return ST_OK;
}

static StatusCode apply_leaderboard(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, BOARD_KEYS, 4)) {
        return ST_SYNTAX;
    }
    char sort_key[32];
    StatusCode status = lex_need_str(line, "sort", sort_key, sizeof(sort_key));
    if (status != ST_OK) {
        return status;
    }
    if (!srch_key_known(sort_key)) {
        return ST_RANGE;
    }
    int64_t top = 0;
    status = lex_need_int(line, "top", &top);
    if (status != ST_OK) {
        return status;
    }
    if (top < 1) {
        return ST_RANGE;
    }
    char status_buf[32];
    bool has_status = false;
    status = lex_opt_str(line, "status", status_buf, sizeof(status_buf), &has_status);
    if (status != ST_OK) {
        return status;
    }
    if (has_status) {
        status = dom_validate_status(status_buf);
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t min_bp = 0;
    bool has_min_bp = false;
    status = lex_opt_int(line, "min_bp", &min_bp, &has_min_bp);
    if (status != ST_OK) {
        return status;
    }
    if (has_min_bp && (min_bp < 0 || min_bp > BP_SCALE)) {
        return ST_RANGE;
    }
    Board board;
    status = srch_build_board(&eng->reg, sort_key, top, has_status, status_buf,
                              has_min_bp, min_bp, &board);
    if (status != ST_OK) {
        return status;
    }
    srch_print_board(&eng->reg, sort_key, top, &board);
    return ST_OK;
}

static StatusCode apply_rollback(OpsEngine *eng, const ParsedLine *line)
{
    if (!lex_reject_extra(line, ROLLBACK_KEYS, 1)) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    StatusCode status = lex_need_int(line, "n", &steps);
    if (status != ST_OK) {
        return status;
    }
    if (steps < 1) {
        return ST_RANGE;
    }
    int64_t restored = 0;
    status = jrn_rollback(eng->journal, &eng->reg, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    met_rollback(steps, restored, reg_goal_count(&eng->reg), reg_net(&eng->reg));
    return ST_OK;
}

StatusCode ops_dispatch(OpsEngine *eng, const ParsedLine *line)
{
    if (strcmp(line->verb, "INCOME") == 0) {
        return apply_income(eng, line);
    }
    if (strcmp(line->verb, "EXPENSE") == 0) {
        return apply_expense(eng, line);
    }
    if (strcmp(line->verb, "GOAL") == 0) {
        return apply_goal(eng, line);
    }
    if (strcmp(line->verb, "FUND") == 0) {
        return apply_fund(eng, line);
    }
    if (strcmp(line->verb, "REPORT") == 0) {
        return apply_report(eng, line);
    }
    if (strcmp(line->verb, "LEADERBOARD") == 0) {
        return apply_leaderboard(eng, line);
    }
    if (strcmp(line->verb, "ROLLBACK") == 0) {
        return apply_rollback(eng, line);
    }
    return ST_UNKNOWN;
}
