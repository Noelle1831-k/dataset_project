"""Deterministic multi-key ranking and earliest-slot search."""

import store


def urgency(task):
    return task.priority * 100000 + (task.deadline - task.duration)


def rank_pending(st, want):
    pending = store.unscheduled_tasks(st)
    pending.sort(key=lambda item: (-urgency(item), item.deadline, item.tid))
    limit = want
    if limit > len(pending):
        limit = len(pending)
    rows = []
    index = 0
    while index < limit:
        task = pending[index]
        rows.append((index + 1, task, urgency(task)))
        index += 1
    return rows


def find_earliest_slot(st, task):
    latest = st.close_min - task.duration
    deadline_bound = task.deadline - task.duration
    if deadline_bound < latest:
        latest = deadline_bound
    if latest < st.open_min:
        return -1
    cursor = st.open_min
    while cursor <= latest:
        if store.slot_free(st, cursor, cursor + task.duration, task.tid):
            return cursor
        jump = store.blocked_end(st, cursor, cursor + task.duration, task.tid)
        if jump <= cursor:
            cursor += 1
            continue
        cursor = jump
    return -1


def top_score(st):
    pending = store.unscheduled_tasks(st)
    if len(pending) == 0:
        return 0
    best = urgency(pending[0])
    for task in pending:
        value = urgency(task)
        if value > best:
            best = value
    return best
