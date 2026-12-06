"""Deterministic multi-key ranking with an explicit row comparator."""


def compare_rows(left, right):
    if left["score"] != right["score"]:
        return -1 if left["score"] > right["score"] else 1
    if left["spend"] != right["spend"]:
        return -1 if left["spend"] > right["spend"] else 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def sort_rows(rows):
    index = 1
    while index < len(rows):
        current = rows[index]
        hole = index
        while hole > 0 and compare_rows(rows[hole - 1], current) > 0:
            rows[hole] = rows[hole - 1]
            hole -= 1
        rows[hole] = current
        index += 1
    return rows


def top_vendors(store, limit, tier):
    rows = []
    for vid in store.all_ids():
        vendor = store.get(vid)
        if tier is not None and vendor["tier"] != tier:
            continue
        rows.append(vendor)
    sort_rows(rows)
    if limit < len(rows):
        return rows[:limit]
    return rows
