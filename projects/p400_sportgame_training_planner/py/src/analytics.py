"""Aggregate statistics and report rendering, all in exact integer units."""


def total_volume(store):
    total = 0
    for item in store.items:
        total += item.volume()
    return total


def total_tonnage(store):
    total = 0
    index = 0
    while index < len(store.items):
        total += store.items[index].tonnage()
        index += 1
    return total


def max_tonnage(store):
    best = 0
    for item in store.items:
        if item.tonnage() > best:
            best = item.tonnage()
    return best


def median_tonnage(store):
    values = []
    for item in store.items:
        values.append(item.tonnage())
    values.sort()
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    low = values[count // 2 - 1]
    high = values[count // 2]
    return (low + high) // 2


def render_stats(store):
    count = len(store.items)
    volume = total_volume(store)
    tonnage = total_tonnage(store)
    cost = store.used_cost()
    mean_volume = 0
    if count > 0:
        mean_volume = volume // count
    return "STATS %d %d %d %d %d %d %d" % (
        count,
        volume,
        tonnage,
        cost,
        mean_volume,
        median_tonnage(store),
        max_tonnage(store),
    )


def render_state(store):
    return "STATE %s %s %d %d %d" % (
        store.athlete,
        store.sport,
        store.capacity,
        store.used_cost(),
        len(store.items),
    )
