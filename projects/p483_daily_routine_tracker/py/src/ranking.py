"""Deterministic ranking and integer knapsack day planning."""

from parser import need_args, parse_int


def ranked(store):
    records = store.sorted_by_id()
    records.sort(key=lambda item: (-item.score(), item.duration, item.rid))
    return records


def top(store, argv):
    need_args(argv, 1)
    limit = parse_int(argv[0], 1, 100)
    records = ranked(store)
    chosen = records[:limit]
    if not chosen:
        return "TOP 0"
    chunks = ["TOP", str(len(chosen))]
    for item in chosen:
        chunks.append(item.rid)
        chunks.append(str(item.score()))
    return " ".join(chunks)


def plan(store, argv):
    need_args(argv, 1)
    budget = parse_int(argv[0], 0, 1440)
    records = store.sorted_by_id()
    count = len(records)
    if count == 0 or budget == 0:
        return "PLAN 0 0 0 -"
    width = budget + 1
    table = []
    for i in range(count + 1):
        table.append([0] * width)
    for i in range(1, count + 1):
        item = records[i - 1]
        value = item.priority * 100 + item.energy
        span = item.duration
        row = table[i]
        prev = table[i - 1]
        for room in range(width):
            best = prev[room]
            if room >= span:
                taken = prev[room - span] + value
                if taken > best:
                    best = taken
            row[room] = best
    chosen = []
    room = budget
    for i in range(count, 0, -1):
        if table[i][room] == table[i - 1][room]:
            continue
        item = records[i - 1]
        chosen.append(item.rid)
        room -= item.duration
    chosen.sort()
    if not chosen:
        return "PLAN 0 0 0 -"
    used = budget - room
    total = table[count][budget]
    return "PLAN %d %d %d %s" % (total, used, len(chosen), ",".join(chosen))
