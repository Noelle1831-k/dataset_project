"""Deterministic multi-key employee ranking over utilization."""
try:
    from . import parser, store
except ImportError:
    import parser
    import store


def employee_metrics(st, emp):
    load = store.emp_load(st, emp["id"])
    active = store.emp_active_count(st, emp["id"])
    util = store.util_bp(load, emp["cap"])
    return load, active, util


def rank_rows(st, limit):
    rows = []
    for emp in st.emps.values():
        load, active, util = employee_metrics(st, emp)
        rows.append((util, load, active, emp["id"], emp["name"], emp["cap"]))
    rows.sort(key=lambda row: (-row[0], -row[1], row[3]))
    return rows[:limit]


def rank_emps(st, k):
    rows = rank_rows(st, k)
    lines = ["RANK %d of %d" % (k, st.emp_count())]
    place = 0
    for row in rows:
        place += 1
        util, load, active, eid, name, cap = row
        lines.append("R %d E%d %s util=%d load=%d/%d active=%d" % (
            place, eid, name, util, load, cap, active))
    return lines
