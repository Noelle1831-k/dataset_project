"""Window utilization, conflict and duration statistics."""

from query import select_tasks


def merged_busy(rows, begin, end):
    spans = []
    for task in rows:
        left = max(begin, task.start)
        right = min(end, task.finish())
        if left < right:
            spans.append((left, right))
    spans.sort()
    total = 0
    cursor = 0
    index = 0
    while index < len(spans):
        left, right = spans[index]
        if index == 0 or left > cursor:
            total += right - left
            cursor = right
        elif right > cursor:
            total += right - cursor
            cursor = right
        index += 1
    return total


def conflict_pairs(rows, begin, end):
    pairs = 0
    for first in range(len(rows)):
        a = rows[first]
        for second in range(first + 1, len(rows)):
            b = rows[second]
            left = max(begin, a.start, b.start)
            right = min(end, a.finish(), b.finish())
            if left < right:
                pairs += 1
    return pairs


def report(store, begin, end):
    rows = select_tasks(store, begin, end)
    count = len(rows)
    width = end - begin
    busy = merged_busy(rows, begin, end)
    util = (busy * 10000) // width if width > 0 else 0
    conflicts = conflict_pairs(rows, begin, end)
    durations = sorted(task.duration for task in rows)
    if count == 0:
        average = 0
        median = 0
    else:
        average = sum(durations) // count
        median = durations[(count - 1) // 2]
    return "REPORT %d %d %d %d %d %d" % (
        count, busy, util, conflicts, average, median)
