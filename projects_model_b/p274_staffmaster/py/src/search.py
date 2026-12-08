"""Predicate filtering, stable multi-key sort and leaderboard projection."""
METRICS = ("skill", "perf", "sat")


def _matches(emp, params):
    if params.get("role") is not None and emp.role != params["role"]:
        return False
    if emp.skill < params.get("min_skill", 0):
        return False
    if emp.salary > params.get("max_salary", 1000):
        return False
    if emp.load > params.get("max_load", 100):
        return False
    if emp.performance() < params.get("min_perf", 0):
        return False
    return True


def filter_employees(employees, params):
    rows = [emp for emp in employees if _matches(emp, params)]
    rows.sort(key=lambda emp: (-emp.skill, emp.salary, emp.eid))
    return rows


def metric_value(emp, metric):
    if metric == "skill":
        return emp.skill
    if metric == "perf":
        return emp.performance()
    if metric == "sat":
        return emp.satisfaction
    return None


def leaderboard(employees, params):
    metric = params.get("metric", "skill")
    top = params.get("top", 5)
    ordered = sorted(employees, key=lambda emp: (-metric_value(emp, metric), emp.eid))
    return ordered[:top]
