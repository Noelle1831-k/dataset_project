""""Integer-cent statistical rollups and canonical output formatting."""

from domain import (
    KIND_EXPENSE,
    KIND_INCOME,
    classify_status,
    savings_credit,
)


def summarize(plan):
    """Compute all report values for one plan without floating point."""
    income = plan.income
    expenses = 0
    categories = {}
    for entry in plan.records:
        if entry.kind == KIND_INCOME:
            income += entry.amount
        elif entry.kind == KIND_EXPENSE:
            expenses += entry.amount
            categories[entry.category] = categories.get(entry.category, 0) + entry.amount
    remaining = income - expenses
    credit = savings_credit(remaining, plan.goal)
    if plan.goal == 0:
        progress = 10000
    else:
        progress = credit * 10000 // plan.goal
    utilization = expenses * 10000 // income if income > 0 else 0
    status = classify_status(income, expenses, plan.goal, credit)
    return {
        "income": income,
        "expenses": expenses,
        "remaining": remaining,
        "savings": credit,
        "goal": plan.goal,
        "progress": progress,
        "utilization": utilization,
        "status": status,
        "categories": categories,
        "txns": len(plan.records),
    }


def metric_value(plan, metric):
    """Extract one integer ranking metric from a summarized plan."""
    values = summarize(plan)
    if metric == "expenses":
        return values["expenses"]
    if metric == "savings":
        return values["savings"]
    if metric == "utilization":
        return values["utilization"]
    return values["remaining"]


def report_lines(plan):
    """Render the report summary and sorted category breakdown."""
    values = summarize(plan)
    lines = [
        "REPORT id=%s income=%d expenses=%d remaining=%d savings=%d "
        "goal=%d progress_bp=%d utilization_bp=%d status=%s txns=%d"
        % (
            plan.id,
            values["income"],
            values["expenses"],
            values["remaining"],
            values["savings"],
            values["goal"],
            values["progress"],
            values["utilization"],
            values["status"],
            values["txns"],
        )
    ]
    counts = {}
    for entry in plan.records:
        if entry.kind == KIND_EXPENSE:
            counts[entry.category] = counts.get(entry.category, 0) + 1
    for category in sorted(values["categories"]):
        lines.append(
            "CATEGORY id=%s category=%s expenses=%d count=%d"
            % (plan.id, category, values["categories"][category], counts[category])
        )
    return lines


def format_scalar(value):
    """Format a signed integer metric as a canonical decimal token."""
    return str(int(value))
