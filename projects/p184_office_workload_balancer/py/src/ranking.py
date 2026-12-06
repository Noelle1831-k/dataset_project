"""Deterministic workload ranking and top-K formatting."""

from parser import parse_int
from store import emp_load


def employee_views(store):
    """Build workload rows for every employee."""
    views = []
    for emp in store["emps"]:
        load = emp_load(store, emp["id"])
        remaining = emp["capacity"] - load
        views.append(
            {
                "id": emp["id"],
                "name": emp["name"],
                "load": load,
                "remaining": remaining,
            }
        )
    return views


def rank_employees(store):
    """Sort by load descending, remaining ascending, then id ascending."""
    views = employee_views(store)
    views.sort(key=lambda row: (-row["load"], row["remaining"], row["id"]))
    return views


def cmd_top(store, args):
    """Format the highest-workload employees, limited by k."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_int(args[0], 1, 100000)
    if limit is None:
        return ["ERR ARG"]
    ranked = rank_employees(store)
    rows = ["TOP " + str(limit)]
    count = 0
    for view in ranked:
        if count >= limit:
            break
        count += 1
        rows.append(
            "{} {} {} {} {}".format(
                count, view["id"], view["name"], view["load"], view["remaining"]
            )
        )
    rows.append("END " + str(count))
    return rows
