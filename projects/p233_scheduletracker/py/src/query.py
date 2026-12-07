"""Filtered listings over the per-day index."""

from parser import CommandError, check_day, check_prio, parse_int


def format_task(task):
    """One protocol row in the fixed QUERY column order."""
    parts = [
        "T",
        task["id"],
        task["title"],
        str(task["start"]),
        str(task["dur"]),
        str(task["prio"]),
        task["status"],
    ]
    return " ".join(parts)


def query_day(store, args):
    """QUERY day [minPrio] -> filtered rows plus a count trailer."""
    if len(args) < 1 or len(args) > 2:
        raise CommandError("E_ARG")
    day = check_day(parse_int(args[0]))
    threshold = 1
    if len(args) == 2:
        threshold = check_prio(parse_int(args[1]))
    rows = []
    total = 0
    for task in store.day_tasks(day):
        if task["prio"] < threshold:
            continue
        rows.append(format_task(task))
        total += 1
    lines = rows + ["N " + str(total)]
    return lines
