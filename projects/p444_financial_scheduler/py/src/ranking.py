from query import scan


def rank_key(entry):
    return (-entry.amount, entry.day, entry.id)


def ordered_entries(store, low, high, kind):
    found = scan(store, low, high, kind)
    found.sort(key=rank_key)
    return found


def trim_top(found, limit):
    if limit <= 0:
        return []
    if limit >= len(found):
        return list(found)
    return found[:limit]


def rank_schedule(store, low, high, limit, kind):
    found = ordered_entries(store, low, high, kind)
    total = len(found)
    if total == 0:
        return [], 0
    shown = trim_top(found, limit)
    return shown, total
