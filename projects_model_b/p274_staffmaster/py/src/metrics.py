"""Integer rollups, percentile helpers and canonical output formatters."""
from domain import format_employee, ROLES


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    index = min(len(ordered) - 1, (len(ordered) * percent) // 100)
    return ordered[index]


def summary_lines(state):
    employees = state.registry.all()
    count = len(employees)
    payroll = sum(emp.salary for emp in employees)
    skills = [emp.skill for emp in employees]
    sats = [emp.satisfaction for emp in employees]
    risky = sum(1 for emp in employees if emp.status() == "AT_RISK")
    star = sum(1 for emp in employees if emp.status() == "STAR")
    if count == 0:
        avg_skill = avg_sat = med = p90 = 0
    else:
        avg_skill = sum(skills) // count
        avg_sat = sum(sats) // count
        med = median(skills)
        p90 = percentile(skills, 90)
    return ["REPORT summary count=%d budget=%d capacity=%d payroll=%d avg_skill=%d avg_sat=%d median_skill=%d p90_skill=%d risky=%d star=%d" %
            (count, state.budget, state.capacity, payroll, avg_skill, avg_sat, med, p90, risky, star)]


def employee_lines(emp):
    return [format_employee(emp)]


def filter_lines(rows, params):
    lines = ["REPORT filter count=%d" % len(rows)]
    lines.extend(format_employee(emp) for emp in rows)
    return lines


def leader_lines(rows, params):
    metric = params.get("metric", "skill")
    lines = ["REPORT leader metric=%s top=%d" % (metric, params.get("top", 5))]
    rank = 0
    for emp in rows:
        rank += 1
        if metric == "skill":
            value = emp.skill
        elif metric == "perf":
            value = emp.performance()
        else:
            value = emp.satisfaction
        lines.append("RANK n=%d id=%s value=%d" % (rank, emp.eid, value))
    return lines
