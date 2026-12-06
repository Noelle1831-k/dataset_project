"""Aggregate statistics and canonical report line formatting."""
try:
    from . import store
except ImportError:
    import store


def format_task(task):
    holder = "-"
    if task["emp"] >= 0:
        holder = str(task["emp"])
    return "TASK %d %s %s h=%d p=%d d=%d emp=%s pct=%d state=%s" % (
        task["id"], task["title"], task["skill"], task["hours"],
        task["priority"], task["deadline"], holder, task["pct"],
        store.task_state(task))


def priority_sum(st):
    total = 0
    for task in st.tasks.values():
        if task["emp"] >= 0 and task["pct"] < 100:
            total += task["priority"]
    return total


def avg_priority_bp(st):
    active_assigned = 0
    total = 0
    for task in st.tasks.values():
        if task["emp"] >= 0 and task["pct"] < 100:
            active_assigned += 1
            total += task["priority"]
    if active_assigned == 0:
        return 0
    return (total * 100) // active_assigned


def stats_lines(st, day):
    emps = store.sorted_emps(st)
    total_load = 0
    total_cap = 0
    at_cap = 0
    for emp in emps:
        load = store.emp_load(st, emp["id"])
        total_load += load
        total_cap += emp["cap"]
        if load >= emp["cap"]:
            at_cap += 1
    opened = 0
    done = 0
    unassigned = 0
    overdue = 0
    for task in st.tasks.values():
        if task["pct"] >= 100:
            done += 1
            continue
        opened += 1
        if task["emp"] < 0:
            unassigned += 1
        if task["deadline"] < day:
            overdue += 1
    lines = ["STATS day=%d" % day,
             "EMP=%d TASK=%d" % (len(emps), len(st.tasks)),
             "OPEN=%d DONE=%d UNASSIGNED=%d" % (opened, done, unassigned),
             "OVERDUE=%d AT_CAP=%d" % (overdue, at_cap),
             "LOAD=%d CAP=%d UTIL=%d" % (
                 total_load, total_cap, store.util_bp(total_load, total_cap)),
             "PRIORITY=%d AVG_PRIORITY=%d" % (priority_sum(st), avg_priority_bp(st))]
    return lines
