"""Deterministic multi-key ranking and greedy priority list scheduling."""

from parser import MAX_ID, in_range, parse_uint
from query import render_task


def rank_key(task):
    """Ascending sort key: highest priority, then earliest deadline, then id."""
    return (-task.prio, task.deadline, task.tid)


def detect_cycle(store):
    """Kahn topological sweep; True when the dependency graph has a cycle."""
    indegree = {}
    children = {}
    for tid in store.sorted_ids():
        indegree[tid] = 0
        children[tid] = []
    for tid in store.sorted_ids():
        task = store.get(tid)
        for dep in task.deps:
            indegree[tid] += 1
            children[dep].append(tid)
    queue = []
    for tid in store.sorted_ids():
        if indegree[tid] == 0:
            queue.append(tid)
    head = 0
    visited = 0
    while head < len(queue):
        tid = queue[head]
        head += 1
        visited += 1
        for child in children[tid]:
            indegree[child] -= 1
            if indegree[child] == 0:
                queue.append(child)
    return visited != store.count()


def prefer(task, incumbent):
    if task.prio != incumbent.prio:
        return task.prio > incumbent.prio
    if task.deadline != incumbent.deadline:
        return task.deadline < incumbent.deadline
    return task.tid < incumbent.tid


def schedule(store, now):
    """Assign start/end times; returns (order, makespan, late) or None on cycle."""
    if detect_cycle(store):
        return None
    finished = {}
    order = []
    total = store.count()
    while len(order) < total:
        best = None
        for tid in store.sorted_ids():
            if tid in finished:
                continue
            task = store.get(tid)
            ready = True
            for dep in task.deps:
                if dep not in finished:
                    ready = False
                    break
            if not ready:
                continue
            if best is None or prefer(task, best):
                best = task
        if best is None:
            return None
        start = now
        for dep in best.deps:
            if finished[dep] > start:
                start = finished[dep]
        finish = start + best.dur
        finished[best.tid] = finish
        order.append((best.tid, start, finish))
    makespan = 0
    late = 0
    for tid, start, finish in order:
        span = finish - now
        if span > makespan:
            makespan = span
        task = store.get(tid)
        if finish > task.deadline:
            late += 1
    return (order, makespan, late)


def handle_rank(store, raw):
    if len(raw) != 1:
        return ["ERR SYNTAX"]
    k = parse_uint(raw[0])
    if not in_range(k, 1, MAX_ID):
        return ["ERR ARG"]
    tasks = []
    for tid in store.sorted_ids():
        tasks.append(store.get(tid))
    tasks.sort(key=rank_key)
    limit = k if k < len(tasks) else len(tasks)
    rows = []
    pos = 1
    while pos <= limit:
        task = tasks[pos - 1]
        rows.append(
            "RANK %d %d %d %d %d" % (pos, task.tid, task.prio, task.dur, task.deadline)
        )
        pos += 1
    rows.append("RANK count=%d" % limit)
    return rows


def handle_plan(store, raw):
    if len(raw) != 1:
        return ["ERR SYNTAX"]
    now = parse_uint(raw[0])
    if not in_range(now, 0, 100000000):
        return ["ERR ARG"]
    result = schedule(store, now)
    if result is None:
        return ["ERR CYCLE"]
    order, makespan, late = result
    rows = []
    for tid, start, finish in order:
        rows.append("SCHED %d %d %d" % (tid, start, finish))
    rows.append("PLAN count=%d makespan=%d late=%d" % (len(order), makespan, late))
    return rows
