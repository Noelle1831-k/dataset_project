"""Range scans, case-insensitive title search and row formatting."""

import parser
import store

ERR_ARGS = "ERR ARGS"
ERR_RANGE = "ERR RANGE"


def list_order(tasks):
    tasks.sort(key=lambda t: (t.start, -t.prio, t.tid))
    return tasks


def range_scan(st, lo, hi):
    rows = []
    for task in st.values():
        if task.start >= lo and task.start <= hi:
            rows.append(task)
    return list_order(rows)


def keyword_scan(st, needle):
    rows = []
    want = needle.lower()
    for task in st.values():
        if want in task.title.lower():
            rows.append(task)
    return list_order(rows)


def format_task(task):
    return "%d %d %d %d %s" % (task.tid, task.prio, task.start, task.end(), task.title)


def format_rows(tasks):
    lines = []
    for task in tasks:
        lines.append(format_task(task))
    return lines


def parse_window(parts):
    """Return (lo, hi) or a tuple with an error string in the first slot."""
    lo = None
    hi = None
    if len(parts) >= 2:
        lo = parser.parse_int(parts[0])
        hi = parser.parse_int(parts[1])
    if lo is None or hi is None:
        return (ERR_ARGS, 0, 0)
    if lo < 0 or hi > store.DAY_MIN or lo > hi:
        return (ERR_RANGE, 0, 0)
    return (None, lo, hi)
