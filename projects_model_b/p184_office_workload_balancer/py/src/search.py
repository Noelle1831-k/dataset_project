"""Predicate filtering, deterministic multi-key sorting and top-K ranking."""

from domain import utilization
from lexer import CommandError, as_int, reject_extra


def parse_filter(args):
    """Decode optional inclusive range predicates with safe defaults."""
    reject_extra(args, ("capacity_min", "skill_min", "load_max"))
    capacity_min = as_int(args.get("capacity_min", "0"), 0, 1000000)
    skill_min = as_int(args.get("skill_min", "0"), 0, 1000000)
    load_max = as_int(args.get("load_max", "1000000"), 0, 1000000)
    return capacity_min, skill_min, load_max


def apply_filter(registry, args, formatter):
    """Scan employees once and emit matches ordered by employee id."""
    capacity_min, skill_min, load_max = parse_filter(args)
    matches = []
    for employee in registry.sorted_employees():
        load = registry.load(employee.emp_id)
        if (employee.capacity >= capacity_min and employee.skill >= skill_min
                and load <= load_max):
            matches.append((employee, load))
    lines = [f"OK FILTER matched={len(matches)}"]
    for employee, load in matches:
        lines.append(formatter(employee, load))
    return lines


def metric_value(employee, load, metric):
    """Return the selected ranking scalar using integer-only arithmetic."""
    util = utilization(load, employee.capacity)
    if metric == "load":
        return load
    if metric == "util":
        return util
    return employee.skill * 100 + (10000 - abs(util - 5000)) // 2


def rank_employees(registry, top, metric):
    """Sort by descending metric, then ascending employee id, and take top K."""
    rows = []
    for employee in registry.sorted_employees():
        load = registry.load(employee.emp_id)
        rows.append((employee, load, metric_value(employee, load, metric)))
    rows.sort(key=lambda row: (-row[2], row[0].emp_id))
    return rows[:top]


def parse_leaderboard(args):
    """Validate the bounded top-K and one of three ranking metrics."""
    reject_extra(args, ("top", "metric"))
    if "top" not in args or "metric" not in args:
        raise CommandError("SYNTAX")
    top = as_int(args["top"], 1, 100)
    metric = args["metric"].lower()
    if metric not in ("load", "util", "score"):
        raise CommandError("ARG")
    return top, metric


def run_leaderboard(registry, args, metrics):
    """Render the rollup header and ranked rows with stable tie-breaking."""
    top, metric = parse_leaderboard(args)
    if not registry.employees:
        raise CommandError("EMPTY")
    rows = rank_employees(registry, top, metric)
    loads = [registry.load(employee.emp_id) for employee in registry.sorted_employees()]
    lines = [metrics.summary_line(registry, loads), f"METRIC name={metric} top={len(rows)}"]
    for position, (employee, load, score) in enumerate(rows, 1):
        lines.append(f"RANK {position} emp={employee.emp_id} name={employee.name} "
                     f"load={load} util={utilization(load, employee.capacity)} score={score}")
    return lines
