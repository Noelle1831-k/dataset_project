#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::handle(const string &verb, const Fields &fields) {
    if (verb == "INCOME") {
        return apply_income(fields);
    }
    if (verb == "EXPENSE") {
        return apply_expense(fields);
    }
    if (verb == "GOAL") {
        return apply_goal(fields);
    }
    if (verb == "FUND") {
        return apply_fund(fields);
    }
    if (verb == "REPORT") {
        return apply_report(fields);
    }
    if (verb == "LEADERBOARD") {
        return apply_leaderboard(fields);
    }
    if (verb == "ROLLBACK") {
        return apply_rollback(fields);
    }
    throw ProtocolError(Code::Unknown);
}

vector<string> OperationEngine::apply_income(const Fields &fields) {
    reject_extra(fields, {"id", "amount", "category"});
    string txn_id = need_str(fields, "id");
    validate_id(txn_id);
    i64 amount = need_int(fields, "amount");
    validate_amount(amount);
    string category = need_str(fields, "category");
    validate_category(category);
    if (registry_.has_txn(txn_id)) {
        throw ProtocolError(Code::Duplicate);
    }
    registry_.check_txn_slot();
    registry_.check_category_slot(category);
    journal_.capture(registry_);
    registry_.add_txn(txn_id, amount, category, "INCOME");
    return {met_income(txn_id, amount, registry_.income_cents, registry_.net_cents())};
}

vector<string> OperationEngine::apply_expense(const Fields &fields) {
    reject_extra(fields, {"id", "amount", "category"});
    string txn_id = need_str(fields, "id");
    validate_id(txn_id);
    i64 amount = need_int(fields, "amount");
    validate_amount(amount);
    string category = need_str(fields, "category");
    validate_category(category);
    if (registry_.has_txn(txn_id)) {
        throw ProtocolError(Code::Duplicate);
    }
    registry_.check_txn_slot();
    registry_.check_category_slot(category);
    journal_.capture(registry_);
    registry_.add_txn(txn_id, amount, category, "EXPENSE");
    return {met_expense(txn_id, amount, registry_.expense_cents, registry_.net_cents())};
}

vector<string> OperationEngine::apply_goal(const Fields &fields) {
    reject_extra(fields, {"id", "target", "due"});
    string goal_id = need_str(fields, "id");
    validate_id(goal_id);
    i64 target = need_int(fields, "target");
    validate_target(target);
    i64 due = need_int(fields, "due");
    validate_due(due);
    if (registry_.has_goal(goal_id)) {
        throw ProtocolError(Code::Duplicate);
    }
    registry_.check_goal_slot();
    journal_.capture(registry_);
    Goal &goal = registry_.add_goal(goal_id, target, due);
    return {met_goal(goal)};
}

vector<string> OperationEngine::apply_fund(const Fields &fields) {
    reject_extra(fields, {"id", "amount"});
    string goal_id = need_str(fields, "id");
    validate_id(goal_id);
    Goal &goal = registry_.find_goal(goal_id);
    i64 amount = need_int(fields, "amount");
    validate_amount(amount);
    i64 before = goal.progress_bp();
    journal_.capture(registry_);
    goal.funded_cents += amount;
    i64 after = goal.progress_bp();
    vector<string> lines;
    lines.push_back(met_fund(goal, amount));
    for (i64 threshold : {5000, 9000}) {
        if (before < threshold && threshold <= after) {
            lines.push_back(met_alert(goal_id, threshold));
        }
    }
    return lines;
}

vector<string> OperationEngine::apply_report(const Fields &fields) {
    reject_extra(fields, {"id", "scope"});
    string goal_id;
    bool has_id = opt_str(fields, "id", goal_id);
    string scope;
    bool has_scope = opt_str(fields, "scope", scope);
    if (has_id && has_scope) {
        throw ProtocolError(Code::Syntax);
    }
    if (has_id) {
        validate_id(goal_id);
        return {met_report(registry_.find_goal(goal_id))};
    }
    if (!has_scope) {
        throw ProtocolError(Code::Syntax);
    }
    if (scope != "all" && scope != "goals") {
        throw ProtocolError(Code::Range);
    }
    return {met_summary(registry_)};
}

vector<string> OperationEngine::apply_leaderboard(const Fields &fields) {
    reject_extra(fields, {"sort", "top", "status", "min_bp"});
    string sort_key = need_str(fields, "sort");
    if (!sort_key_known(sort_key)) {
        throw ProtocolError(Code::Range);
    }
    i64 top = need_int(fields, "top");
    if (top < 1) {
        throw ProtocolError(Code::Range);
    }
    string status;
    bool has_status = opt_str(fields, "status", status);
    if (has_status) {
        validate_status(status);
    }
    bool has_min_bp = false;
    i64 min_bp = opt_int(fields, "min_bp", has_min_bp);
    if (has_min_bp && (min_bp < 0 || min_bp > BP_SCALE)) {
        throw ProtocolError(Code::Range);
    }
    Board board = build_leaderboard(registry_.goal_list(), sort_key, top,
                                    has_status, status, has_min_bp, min_bp);
    return format_leaderboard(sort_key, top, board.count, board);
}

vector<string> OperationEngine::apply_rollback(const Fields &fields) {
    reject_extra(fields, {"n"});
    i64 steps = need_int(fields, "n");
    if (steps < 1) {
        throw ProtocolError(Code::Range);
    }
    size_t restored = journal_.rollback(registry_, steps);
    return {met_rollback(steps, static_cast<i64>(restored),
                         registry_.goal_count(), registry_.net_cents())};
}
