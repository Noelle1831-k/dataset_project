"""Deterministic multi-key ordering used by the schedule planner."""


def comes_before(left, right):
    """Priority first, then deadline, duration, and ascending ID."""
    if left.priority != right.priority:
        return left.priority > right.priority
    if left.deadline != right.deadline:
        return left.deadline < right.deadline
    if left.duration != right.duration:
        return left.duration < right.duration
    return left.id < right.id


def merge(left, right):
    """Stable merge of two already ordered task runs."""
    result = []
    i = 0
    j = 0
    while i < len(left) and j < len(right):
        if comes_before(left[i], right[j]):
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    while i < len(left):
        result.append(left[i])
        i += 1
    while j < len(right):
        result.append(right[j])
        j += 1
    return result


def merge_sort(items):
    """Top-down merge sort with a total tie-break order."""
    if len(items) <= 1:
        return items[:]
    middle = len(items) // 2
    left = merge_sort(items[:middle])
    right = merge_sort(items[middle:])
    return merge(left, right)


def schedule_order(tasks):
    """Open tasks ordered for the greedy allocation pass."""
    eligible = []
    for task in tasks:
        if not task.done:
            eligible.append(task)
    return merge_sort(eligible)
