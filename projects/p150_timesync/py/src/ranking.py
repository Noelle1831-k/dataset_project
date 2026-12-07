"""Deterministic multi-key ranking and weighted interval planning."""

import store


def top_k(st, k):
    rows = st.values()
    rows.sort(key=lambda t: (-t.prio, t.start, t.tid))
    if k < len(rows):
        return rows[:k]
    return rows


def plan_window(st, lo, hi):
    candidates = []
    for task in st.values():
        if task.start >= lo and task.end() <= hi:
            candidates.append(task)
    candidates.sort(key=lambda t: t.tid)
    span = hi - lo + 1
    best = [None] * span
    choice = [None] * span
    best[0] = (0, 0, 0)
    for offset in range(1, span):
        minute = lo + offset
        keep = best[offset - 1]
        pick = keep
        pick_task = None
        for task in candidates:
            if task.end() != minute:
                continue
            prev = best[task.start - lo]
            score = (prev[0] + task.prio, prev[1] - task.dur, prev[2] - 1)
            if score > pick:
                pick = score
                pick_task = task
        best[offset] = pick
        choice[offset] = pick_task
    selected = []
    offset = span - 1
    while offset > 0:
        task = choice[offset]
        if task is not None:
            selected.append(task)
            offset = task.start - lo
        else:
            offset -= 1
    selected.sort(key=lambda t: (t.start, t.tid))
    score = best[span - 1]
    return (selected, score[0], -score[1], -score[2])
