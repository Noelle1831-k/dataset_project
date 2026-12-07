"""Filtering, listing and canonical TASK line rendering."""

from parser import MAX_DEADLINE, format_deps, in_range, parse_uint


def render_task(task):
    return "TASK %d %d %d %d %s" % (
        task.tid,
        task.dur,
        task.prio,
        task.deadline,
        format_deps(task.deps),
    )


def all_tasks(store):
    rows = []
    for tid in store.sorted_ids():
        rows.append(render_task(store.get(tid)))
    return rows


def matching_tasks(store, prio_min, dl_max):
    rows = []
    for tid in store.sorted_ids():
        task = store.get(tid)
        if task.prio < prio_min:
            continue
        if task.deadline > dl_max:
            continue
        rows.append(render_task(task))
    return rows


def handle_list(store, raw):
    if len(raw) != 0:
        return ["ERR SYNTAX"]
    rows = all_tasks(store)
    rows.append("LIST count=%d" % len(rows))
    return rows


def handle_query(store, raw):
    if len(raw) != 2:
        return ["ERR SYNTAX"]
    prio_min = parse_uint(raw[0])
    dl_max = parse_uint(raw[1])
    if not in_range(prio_min, 0, 100):
        return ["ERR ARG"]
    if not in_range(dl_max, 0, MAX_DEADLINE):
        return ["ERR ARG"]
    rows = matching_tasks(store, prio_min, dl_max)
    rows.append("QUERY count=%d" % len(rows))
    return rows
