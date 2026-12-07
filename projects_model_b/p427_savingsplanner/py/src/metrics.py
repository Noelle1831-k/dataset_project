"""Rollup statistics and canonical, parity-safe output formatting."""
from domain import BP_SCALE, gap_of
from registry import summarize_goals


def mean_floor(values):
    """Integer floor mean of a non-negative sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_floor(values):
    """Floor median; even samples average the two middle values downward."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def format_income(txn_id, amount, total_income, net):
    return "OK INCOME id=%s amount=%d total_income=%d net=%d" % (
        txn_id, amount, total_income, net)


def format_expense(txn_id, amount, total_expense, net):
    return "OK EXPENSE id=%s amount=%d total_expense=%d net=%d" % (
        txn_id, amount, total_expense, net)


def format_goal(goal):
    return "OK GOAL id=%s target=%d due=%d status=%s" % (
        goal.goal_id, goal.target_cents, goal.due_day, goal.status())


def format_fund(goal, amount):
    return "OK FUND id=%s amount=%d funded=%d progress_bp=%d status=%s" % (
        goal.goal_id, amount, goal.funded_cents, goal.progress_bp(),
        goal.status())


def format_alert(goal_id, threshold):
    return "ALERT THRESHOLD id=%s bp=%d" % (goal_id, threshold)


def format_report(goal):
    return ("REPORT id=%s target=%d funded=%d gap=%d progress_bp=%d "
            "status=%s due=%d") % (
        goal.goal_id, goal.target_cents, goal.funded_cents,
        gap_of(goal.funded_cents, goal.target_cents), goal.progress_bp(),
        goal.status(), goal.due_day)


def format_summary(registry):
    goals = registry.goal_list()
    sum_target, sum_funded, sum_gap, values = summarize_goals(goals)
    if sum_target > 0:
        aggregate_bp = (sum_funded * BP_SCALE) // sum_target
        if aggregate_bp > BP_SCALE:
            aggregate_bp = BP_SCALE
    else:
        aggregate_bp = 0
    top_name, top_amount = registry.top_expense_category()
    return ("SUMMARY goals=%d target=%d funded=%d gap=%d progress_bp=%d "
            "mean_bp=%d median_bp=%d complete=%d net=%d income=%d expense=%d "
            "top_expense=%s top_expense_amount=%d") % (
        len(goals), sum_target, sum_funded, sum_gap, aggregate_bp,
        mean_floor(values), median_floor(values), registry.complete_count(),
        registry.net_cents(), registry.income_cents, registry.expense_cents,
        top_name, top_amount)


def format_rollback(steps, restored, goal_count, net):
    return "ROLLBACK n=%d restored=%d goals=%d net=%d" % (
        steps, restored, goal_count, net)


def status_rank(status):
    """Stable presentation order for status values in diagnostics."""
    if status == "COMPLETE":
        return 2
    if status == "ACTIVE":
        return 1
    if status == "IDLE":
        return 0
    return -1


def unscaled(bp):
    """Renders basis points as an exact permille-free integer percent."""
    return bp // 100
