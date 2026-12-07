"""Deterministic multi-key ranking and greedy plan ordering."""

from functools import cmp_to_key


def ratio_greater(done_a, dur_a, done_b, dur_b):
    return done_a * dur_b > done_b * dur_a


def top_compare(row_a, row_b):
    task_a = row_a[1]
    task_b = row_b[1]
    if task_a['prio'] != task_b['prio']:
        return -1 if task_a['prio'] > task_b['prio'] else 1
    left = task_a['done'] * task_b['dur']
    right = task_b['done'] * task_a['dur']
    if left != right:
        return -1 if left > right else 1
    if task_a['deadline'] != task_b['deadline']:
        return -1 if task_a['deadline'] < task_b['deadline'] else 1
    if row_a[0] < row_b[0]:
        return -1
    if row_a[0] > row_b[0]:
        return 1
    return 0


def rank_tasks(rows):
    return sorted(rows, key=cmp_to_key(top_compare))


def plan_key(row):
    task_id = row[0]
    task = row[1]
    return (-task['prio'], task['deadline'], task_id)


def sort_for_plan(rows):
    ordered = sorted(rows, key=plan_key)
    return ordered


def pick_within(rows, budget):
    used = 0
    cursor = 0
    placed = []
    skipped = []
    for task_id, task, left in rows:
        if left <= budget - used:
            placed.append((task_id, cursor, left))
            cursor += left
            used += left
        else:
            skipped.append((task_id, left))
    return placed, skipped, used
