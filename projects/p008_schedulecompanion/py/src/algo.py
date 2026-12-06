"""Pure algorithms: scoring, greedy slot allocation, ranking and load bucketing."""

BUCKET = 120
BUCKETS = 12


def alloc_key(task):
    weight = 100 - task.progress
    return (-(task.priority * 100 + weight), task.duration, task.tid)


def recommend_score(task):
    bonus = 50 if task.duration <= 60 else 0
    return task.priority * 1000 + (100 - task.progress) * 5 + bonus


def recommend_key(task):
    return (-recommend_score(task), task.duration, task.tid)


def overlaps(start, duration, intervals):
    end = start + duration
    for (a, b) in intervals:
        if start < b and a < end:
            return True
    return False


def greedy_allocate(tasks, intervals):
    """Pack unallocated tasks sequentially; conflicts get re-queued one round."""
    pending = []
    for t in tasks:
        if t.slot == 0:
            pending.append(t)
    pending.sort(key=alloc_key)
    assigned = []
    cursor = 0
    queue = list(pending)
    rounds = 0
    while queue and rounds <= len(pending):
        rounds += 1
        retry = []
        i = 0
        while i < len(queue):
            t = queue[i]
            start = cursor
            if not overlaps(start, t.duration, intervals):
                t.slot = start if start > 0 else 1
                intervals.append((t.slot, t.slot + t.duration))
                cursor = t.slot + t.duration
                assigned.append(t)
            else:
                nxt = -1
                for (a, b) in intervals:
                    if b >= start:
                        nxt = b
                        break
                cursor = nxt if nxt > cursor else cursor + 1
                retry.append(t)
            i += 1
        queue = retry
    return assigned, cursor


def load_buckets(tasks):
    counts = [0] * BUCKETS
    for t in tasks:
        if t.slot <= 0:
            continue
        idx = t.slot // BUCKET
        if idx >= BUCKETS:
            idx = BUCKETS - 1
        counts[idx] += 1
    return counts


def busiest(counts):
    best = 0
    idx = -1
    for i in range(len(counts)):
        if counts[i] > best:
            best = counts[i]
            idx = i
    minute = idx * BUCKET if idx >= 0 else 0
    return minute, best


def in_window(progress, lo, hi):
    return lo <= progress <= hi


def query_key(task):
    return (-task.priority, -task.progress, task.tid)


def averages(total, count):
    if count == 0:
        return 0.0
    return total / float(count)
