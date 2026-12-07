def color_score(stop):
    weighted = 299 * stop.r + 587 * stop.g + 114 * stop.b
    return (weighted * (stop.a + 1)) // 256


def ranked_stops(store):
    rows = []
    for item in store.items:
        rows.append((color_score(item), item.pos, item.sid, item))
    rows.sort(key=lambda row: (-row[0], row[1], row[2]))
    return rows


def top_stop(store):
    rows = ranked_stops(store)
    if len(rows) == 0:
        return None
    return rows[0][3]


def format_top(store, count):
    if count < 1 or count > 50:
        return ["ERR RANGE"]
    rows = ranked_stops(store)
    size = min(count, len(rows))
    lines = ["OK TOP %d" % size]
    for index in range(size):
        score, _, sid, _ = rows[index]
        lines.append("RANK %d %s %d" % (index + 1, sid, score))
    return lines
