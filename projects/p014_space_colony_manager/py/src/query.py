TYPES = ("HAB", "LAB", "MINE", "REACTOR", "FARM")


def filter_structures(colony, kind=None):
    if kind is None or kind == "ALL":
        return list(colony.structures)
    result = []
    for item in colony.structures:
        if item.kind == kind:
            result.append(item)
    return result


def type_counts(colony):
    counts = {}
    for kind in TYPES:
        counts[kind] = 0
    for item in colony.structures:
        counts[item.kind] += 1
    return counts


def level_extremes(items):
    if not items:
        return 0, 0
    low = items[0].level
    high = items[0].level
    for item in items:
        if item.level < low:
            low = item.level
        if item.level > high:
            high = item.level
    return low, high


def level_total(items):
    total = 0
    for item in items:
        total += item.level
    return total
