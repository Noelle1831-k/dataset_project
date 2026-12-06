"""REPORT dispatch: listings, employee drill-down, overdue and search."""
try:
    from . import parser, store, ranking, analytics
except ImportError:
    import parser
    import store
    import ranking
    import analytics


def report(st, toks):
    if len(toks) < 1:
        return ["ERR PARSE"]
    mode = toks[0]
    if mode == "EMP":
        if len(toks) == 1:
            return report_emps(st)
        if len(toks) == 2:
            return report_one_emp(st, toks[1])
        return ["ERR PARSE"]
    if mode == "TASKS" and len(toks) == 1:
        return report_tasks(st)
    if mode == "OVERDUE" and len(toks) == 2:
        return report_overdue(st, toks[1])
    if mode == "RANK" and len(toks) == 2:
        return report_rank(st, toks[1])
    if mode == "STATS" and len(toks) == 2:
        return report_stats(st, toks[1])
    if mode == "SEARCH" and len(toks) == 2:
        return report_search(st, toks[1])
    return ["ERR UNKNOWN"]


def report_emps(st):
    lines = []
    for emp in store.sorted_emps(st):
        load = store.emp_load(st, emp["id"])
        active = store.emp_active_count(st, emp["id"])
        free = emp["cap"] - load
        lines.append("EMP %d %s cap=%d load=%d free=%d tasks=%d util=%d" % (
            emp["id"], emp["name"], emp["cap"], load, free, active,
            store.util_bp(load, emp["cap"])))
    return lines


def report_tasks(st):
    lines = []
    for task in store.sorted_tasks(st):
        lines.append(analytics.format_task(task))
    return lines


def report_one_emp(st, tok):
    eid = parser.parse_int(tok)
    if eid is None:
        return ["ERR PARSE"]
    emp = store.find_emp(st, eid)
    if emp is None:
        return ["ERR NO_EMP"]
    load = store.emp_load(st, eid)
    lines = ["EMP %d %s load=%d/%d tasks=%d" % (
        eid, emp["name"], load, emp["cap"], store.emp_active_count(st, eid))]
    picked = store.emp_tasks(st, eid)
    picked.sort(key=lambda task: (task["deadline"], -task["priority"], task["id"]))
    for task in picked:
        lines.append(analytics.format_task(task))
    return lines


def report_overdue(st, tok):
    day = parser.parse_int(tok)
    if day is None:
        return ["ERR PARSE"]
    if not parser.in_range(day, 0, 100000):
        return ["ERR RANGE"]
    picked = []
    for task in store.sorted_tasks(st):
        if task["pct"] < 100 and task["deadline"] < day:
            picked.append(task)
    picked.sort(key=lambda task: (task["deadline"], task["id"]))
    lines = ["OVERDUE %d count=%d" % (day, len(picked))]
    for task in picked:
        lines.append(analytics.format_task(task))
    return lines


def report_rank(st, tok):
    k = parser.parse_int(tok)
    if k is None:
        return ["ERR PARSE"]
    if not parser.in_range(k, 1, 1000):
        return ["ERR RANGE"]
    return ranking.rank_emps(st, k)


def report_stats(st, tok):
    day = parser.parse_int(tok)
    if day is None:
        return ["ERR PARSE"]
    if not parser.in_range(day, 0, 100000):
        return ["ERR RANGE"]
    return analytics.stats_lines(st, day)


def report_search(st, tok):
    if not parser.is_word(tok, 16):
        return ["ERR PARSE"]
    picked = []
    for task in store.sorted_tasks(st):
        if task["skill"] == tok:
            picked.append(task)
    picked.sort(key=lambda task: (-task["priority"], task["deadline"], task["id"]))
    lines = ["SEARCH %s count=%d" % (tok, len(picked))]
    for task in picked:
        lines.append(analytics.format_task(task))
    return lines
