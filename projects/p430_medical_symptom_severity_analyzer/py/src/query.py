"""Range scanning and predicate matching over symptom records."""


def lower_bound(records, target):
    low = 0
    high = len(records)
    while low < high:
        mid = low + (high - low) // 2
        if records[mid]["day"] < target:
            low = mid + 1
        else:
            high = mid
    return low


def filter_range(store, sym, start_day, end_day):
    rows = []
    ordered = store.sorted_records()
    index = lower_bound(ordered, start_day)
    while index < len(ordered):
        rec = ordered[index]
        if rec["day"] > end_day:
            break
        if sym == "*" or rec["sym"] == sym:
            rows.append(dict(rec))
        index += 1
    return rows


def count_by_symptom(store, sym):
    total = 0
    for rec in store.records:
        if rec["sym"] == sym:
            total += 1
    return total
