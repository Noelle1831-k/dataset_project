"""Deterministic multi-key ranking and histogram construction."""


def rank_records(records):
    return sorted(records, key=lambda rec: (-rec[7], rec[0]))


def run_top(store, limit, kind):
    records = store.all_records()
    if kind:
        records = [rec for rec in records if rec[2] == kind]
    records = rank_records(records)
    shown = min(limit, len(records))
    lines = ["TOP " + str(shown)]
    for index in range(shown):
        record = records[index]
        lines.append("R " + str(index + 1) + " " + record[0] + " " + str(record[7]))
    return lines


def histogram(records, field):
    counts = {}
    for record in records:
        if field == "kind":
            key = record[2]
        else:
            key = record[3]
        counts[key] = counts.get(key, 0) + 1
    ordered = sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))
    return ordered


def run_hist(store, field):
    ordered = histogram(store.all_records(), field)
    lines = ["HIST " + str(len(ordered))]
    for value, count in ordered:
        lines.append("B " + value + " " + str(count))
    return lines
