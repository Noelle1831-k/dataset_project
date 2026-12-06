"""Aggregate workload statistics and report formatting."""

from store import emp_load


def summarize(store):
    """Compute all integer statistics required by STATS."""
    active = 0
    done = 0
    pending = 0
    effort = 0
    for task in store["tasks"]:
        if task["status"] == "active":
            active += 1
            effort += task["effort"]
        elif task["status"] == "done":
            done += 1
        else:
            pending += 1
    max_load = 0
    for emp in store["emps"]:
        load = emp_load(store, emp["id"])
        if load > max_load:
            max_load = load
    mean = 0
    if active > 0:
        mean = effort // active
    return {
        "emps": len(store["emps"]),
        "tasks": len(store["tasks"]),
        "active": active,
        "done": done,
        "pending": pending,
        "effort": effort,
        "mean": mean,
        "max": max_load,
    }


def cmd_stats(store, args):
    """Format a single deterministic statistical summary line."""
    if len(args) != 0:
        return ["ERR SYNTAX"]
    data = summarize(store)
    line = (
        "STATS EMP={} TASKS={} ACTIVE={} DONE={} PENDING={} "
        "EFFORT={} MEAN={} MAX={}"
    ).format(
        data["emps"],
        data["tasks"],
        data["active"],
        data["done"],
        data["pending"],
        data["effort"],
        data["mean"],
        data["max"],
    )
    return [line]
