def descending_key(item):
    return (-item.value, item.ident)


def sort_descending(items):
    return sorted(items, key=descending_key)


def ascending_key(item):
    return (item.value, item.ident)


def sort_by_value(items):
    return sorted(items, key=ascending_key)


def top_k(items, count):
    if count <= 0:
        return []
    ordered = sort_descending(items)
    return ordered[:count]


def by_deviation(items, center):
    ranked = []
    for item in items:
        deviation = abs(item.value - center)
        ranked.append((deviation, item))
    ranked.sort(key=lambda pair: (-pair[0], pair[1].ident))
    result = []
    for pair in ranked:
        result.append(pair[1])
    return result
