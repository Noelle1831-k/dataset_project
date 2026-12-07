"""Cash-flow projections, obligation ratios and fixed report formatting."""

import domain
import lexer

REPORT_KEYS = ("month", "horizon", "budget")
BUDGET_MAX = 1000000000000
RATIO_TIGHT = 9000


def parse_report(pairs):
    """Validate REPORT arguments and return (month, horizon, budget)."""
    for key in pairs:
        if key not in REPORT_KEYS:
            return "E_SYNTAX", (0, 0, 0)
    if lexer.missing_keys(pairs, REPORT_KEYS):
        return "E_ARG", (0, 0, 0)
    month, horizon, budget = 0, 0, 0
    for key in REPORT_KEYS:
        code, value = lexer.decode_int(pairs[key])
        if code != "OK":
            return code, (0, 0, 0)
        if key == "month":
            month = value
        elif key == "horizon":
            horizon = value
        else:
            budget = value
    if not 1 <= month <= 12:
        return "E_RANGE", (0, 0, 0)
    if not 1 <= horizon <= 31:
        return "E_RANGE", (0, 0, 0)
    if not 0 <= budget <= BUDGET_MAX:
        return "E_RANGE", (0, 0, 0)
    return "OK", (month, horizon, budget)


def _total(entries, kind):
    """Integer cent total for one entity kind."""
    total = 0
    for entry in entries:
        if entry.kind == kind:
            total += entry.amount
    return total


def _shortfall(due, horizon, budget):
    """Earliest day whose closing balance is negative, processing income first."""
    balance = budget
    day = 1
    while day <= horizon:
        for entry in due:
            if entry.day == day and entry.kind == domain.KIND_INCOME:
                balance += entry.amount
        for entry in due:
            if entry.day == day and entry.kind == domain.KIND_EXPENSE:
                balance -= entry.amount
                if balance < 0:
                    return day
        day += 1
    return 0


def project(registry, month, horizon, budget):
    """Compute the month/horizon cash-flow projection."""
    scoped = [
        entry for entry in registry.entries()
        if entry.status == domain.STATUS_ACTIVE and domain.in_month_scope(entry, month)
    ]
    due = [entry for entry in scoped if entry.day <= horizon]
    income = _total(due, domain.KIND_INCOME)
    expense = _total(due, domain.KIND_EXPENSE)
    if income > 0:
        ratio = expense * 10000 // income
    else:
        ratio = 10000 if expense > 0 else 0
    shortfall = _shortfall(due, horizon, budget)
    if shortfall > 0:
        alert = "CRITICAL"
    elif ratio >= RATIO_TIGHT:
        alert = "TIGHT"
    else:
        alert = "SAFE"
    return {
        "income": income, "expense": expense, "net": income - expense,
        "ratio": ratio, "count": len(due), "shortfall": shortfall, "alert": alert,
    }


def render_report(result):
    """Render the seven canonical REPORT output lines."""
    return [
        "INCOME {}".format(result["income"]),
        "EXPENSE {}".format(result["expense"]),
        "NET {}".format(result["net"]),
        "RATIO {}".format(result["ratio"]),
        "COUNT {}".format(result["count"]),
        "SHORTFALL {}".format(result["shortfall"]),
        "ALERT {}".format(result["alert"]),
    ]
