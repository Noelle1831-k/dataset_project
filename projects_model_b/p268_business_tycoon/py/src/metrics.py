"""Financial and staff rollups plus canonical report rendering."""

from search import filter_staff, leaderboard


def integer_mean(values):
    """Non-negative floor mean, safely defined for an empty list."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    """Deterministic integer median using the lower middle when even."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def staff_metrics(state, registry, capacity):
    """Build the aggregate metric tuple used by REPORT."""
    employees = registry.all()
    skills = [employee.skill for employee in employees]
    salaries = [employee.salary for employee in employees]
    return {
        "mean_skill": integer_mean(skills),
        "median_salary": lower_median(salaries),
        "capacity": capacity,
    }


def report_lines(state, registry, capacity, role, sort_key, top):
    """Render summary, metrics, optional scope, and ranked employee rows."""
    metrics = staff_metrics(state, registry, capacity)
    profit = state.total_revenue - state.total_cost
    lines = [
        "REPORT turn={} capital={} revenue={} cost={} profit={} staff={}".format(
            state.turn,
            state.capital,
            state.total_revenue,
            state.total_cost,
            profit,
            registry.count(),
        ),
        "METRICS mean_skill={} median_salary={} capacity={}".format(
            metrics["mean_skill"], metrics["median_salary"], metrics["capacity"]
        ),
    ]
    if role is not None:
        scoped = filter_staff(registry.all(), role)
        lines.append("FILTER role={} count={}".format(role, len(scoped)))
    chosen = leaderboard(registry.all(), role, sort_key, top)
    if not chosen:
        lines.append("EMPTY")
        return lines
    for rank, employee in enumerate(chosen, 1):
        lines.append("EMP rank={} {}".format(rank, employee.canonical()))
    return lines
