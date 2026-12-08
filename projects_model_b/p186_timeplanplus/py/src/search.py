"""Predicate filtering, deterministic sorting and top-K projection."""
from lexer import has_keys, to_int


def query(registry, pairs):
    """Filter tasks and render a stable, bounded result table."""
    if not has_keys(pairs, ("state", "sort", "limit"),
                    ("state", "sort", "limit")):
        return ["ERR SYNTAX"]
    state = pairs["state"]
    sort_key = pairs["sort"]
    limit = to_int(pairs["limit"], 0, 100)
    if state not in ("all", "open", "done") or sort_key not in (
            "deadline", "priority", "ratio", "id") or limit is None:
        return ["ERR BAD_ARG"]
    rows = [t for t in registry.tasks.values()
            if state == "all" or t.status().lower() == state]
    if sort_key == "deadline":
        rows.sort(key=lambda t: (t.deadline, t.priority, t.id))
    elif sort_key == "priority":
        rows.sort(key=lambda t: (t.priority, t.deadline, t.id))
    elif sort_key == "ratio":
        rows.sort(key=lambda t: (-t.ratio_bp(), t.id))
    else:
        rows.sort(key=lambda t: t.id)
    shown = rows if limit == 0 else rows[:limit]
    lines = ["RESULT count=%d" % len(rows)]
    for task in shown:
        lines.append("ROW %s %s p=%d due=%d done=%d est=%d bp=%d state=%s" %
                     (task.id, task.title, task.priority, task.deadline,
                      task.done, task.estimate, task.ratio_bp(), task.status()))
    return lines
