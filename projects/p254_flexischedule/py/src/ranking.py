"""Deterministic multi-key ordering and greedy day packing."""


def fixed_key(task):
    return (0, task.tid)


def flex_key(task):
    return (-task.prio, -task.dur, task.tid)


def rank_candidates(store):
    fixed = []
    flex = []
    for tid in store.order:
        task = store.get(tid)
        if task is None:
            continue
        if task.fixed == 1:
            fixed.append(task)
        else:
            flex.append(task)
    fixed.sort(key=fixed_key)
    flex.sort(key=flex_key)
    queue = []
    for task in fixed:
        queue.append(task)
    for task in flex:
        queue.append(task)
    return queue


def fits(work, used, brk, dur, placed_count):
    cost = dur if placed_count == 0 else brk + dur
    return used + cost <= work


def pack(store):
    queue = rank_candidates(store)
    placed = []
    used = 0
    skipped = 0
    for task in queue:
        if fits(store.work, used, store.brk, task.dur, len(placed)):
            start = used
            if len(placed) > 0:
                start += store.brk
            end = start + task.dur
            placed.append((task.tid, start, end))
            used = end
        else:
            skipped += 1
            continue
    return {"placed": placed, "used": used, "skipped": skipped}


def render_plan(store):
    plan = pack(store)
    placed = plan["placed"]
    left = store.work - plan["used"]
    if left < 0:
        left = 0
    lines = ["PLAN %d %d %d" % (len(placed), plan["used"], left)]
    for tid, start, end in placed:
        lines.append("S %d %d %d" % (tid, start, end))
    return lines


def top_k(store, k):
    queue = rank_candidates(store)
    picked = []
    limit = k
    if limit > len(queue):
        limit = len(queue)
    idx = 0
    while idx < limit:
        picked.append(queue[idx])
        idx += 1
    return picked
