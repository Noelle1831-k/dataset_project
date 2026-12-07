"""Aggregate statistics, median/mean scans and single-line report formatting."""

from parser import Err, need


def state_line(state, toks):
    """One-line snapshot of every headline counter."""
    need(toks, 1)
    return [
        "STATE cash=%d cap=%d tick=%d emps=%d skus=%d stock=%d mkt=%d level=%d profit=%d"
        % (
            state.cash,
            state.capacity,
            state.tick,
            len(state.employees),
            len(state.skus),
            state.stock_total(),
            state.marketing,
            state.level(),
            state.profit,
        )
    ]


def skill_profile(state):
    """Mean, lower median, extremes and star count over employee skills."""
    values = []
    for emp_id in state.emp_ids():
        values.append(state.employees[emp_id]["skill"])
    if len(values) == 0:
        return (0, 0, 0, 0, 0)
    values.sort()
    total = 0
    stars = 0
    for value in values:
        total += value
        if value >= 90:
            stars += 1
    mean = total // len(values)
    median = values[(len(values) - 1) // 2]
    return (mean, median, values[0], values[-1], stars)


def stats_line(state, toks):
    """Full business report: cash flow, capacity use and workforce quality."""
    need(toks, 1)
    mean, median, low, high, stars = skill_profile(state)
    stock = state.stock_total()
    basis = state.basis_total()
    util = 0
    if state.capacity > 0:
        util = stock * 100 // state.capacity
    return [
        "STATS cash=%d revenue=%d profit=%d payroll=%d emps=%d skus=%d stock=%d basis=%d "
        "avg_skill=%d median_skill=%d min_skill=%d max_skill=%d stars=%d util=%d mkt=%d "
        "level=%d tick=%d"
        % (
            state.cash,
            state.revenue,
            state.profit,
            state.payroll(),
            len(state.employees),
            len(state.skus),
            stock,
            basis,
            mean,
            median,
            low,
            high,
            stars,
            util,
            state.marketing,
            state.level(),
            state.tick,
        )
    ]
