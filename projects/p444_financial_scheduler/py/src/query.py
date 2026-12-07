from store import all_rows


def in_window(entry, low, high):
    return entry.day >= low and entry.day <= high


def matches_kind(entry, kind):
    return kind is None or entry.kind == kind


def scan(store, low, high, kind):
    found = []
    for entry in all_rows(store):
        if not in_window(entry, low, high):
            continue
        if not matches_kind(entry, kind):
            continue
        found.append(entry)
    return found


def list_schedule(store, low, high, kind):
    found = scan(store, low, high, kind)
    found.sort(key=lambda item: (item.day, item.id))
    return found


def collect_category(store, low, high, category):
    found = []
    for entry in all_rows(store):
        if entry.day < low or entry.day > high:
            continue
        if entry.category != category:
            continue
        found.append(entry)
    return found
