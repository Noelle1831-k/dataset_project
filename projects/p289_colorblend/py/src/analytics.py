from ranking import top_stop


def compute_stats(store):
    count = len(store.items)
    if count == 0:
        return (0, 0, 0, 0, 0, 0, 0, "-")
    total_pos = 0
    total_r = 0
    total_g = 0
    total_b = 0
    total_a = 0
    low = store.items[0].pos
    high = low
    for item in store.items:
        total_pos += item.pos
        total_r += item.r
        total_g += item.g
        total_b += item.b
        total_a += item.a
        if item.pos < low:
            low = item.pos
        if item.pos > high:
            high = item.pos
    brightest = top_stop(store).sid
    return (count, total_pos // count, total_r // count, total_g // count,
            total_b // count, total_a // count, high - low, brightest)


def format_stats(store):
    values = compute_stats(store)
    return "STATS %d %d %d %d %d %d %d %s" % values
