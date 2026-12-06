def predicate(record, category, low, high):
    if category != "ALL" and record["category"] != category:
        return False
    severity = record["severity"]
    return low <= severity <= high


def filter_records(store, category, low, high):
    selected = []
    for record in store.all_records():
        if predicate(record, category, low, high):
            selected.append(dict(record))
    selected.sort(key=lambda item: (-item["severity"], item["id"]))
    return selected


def scan_sources(store, fragment):
    hits = []
    lowered = fragment.lower()
    for record in store.all_records():
        if lowered in record["source"].lower():
            hits.append(dict(record))
    return hits


def category_scan(store, category):
    matches = []
    for record in store.all_records():
        if record["category"] == category:
            matches.append(record["id"])
    return matches


def range_bounds(records, low, high):
    inside = 0
    outside = 0
    for record in records:
        if low <= record["severity"] <= high:
            inside += 1
        else:
            outside += 1
    return inside, outside
