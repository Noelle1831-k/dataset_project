"""Deterministic multi-key stop ranking with a reachability graph metric."""

METRICS = ("OUT", "IN", "REACH")


def reachable_count(store, start):
    """Count distinct stops reachable from start in one or more hops."""
    visited = {start: True}
    stack = [start]
    count = 0
    while len(stack) > 0:
        node = stack.pop()
        for route in store.routes_from(node):
            nxt = route["to"]
            if nxt in visited:
                continue
            visited[nxt] = True
            count += 1
            stack.append(nxt)
    return count


def metric_value(store, stop_id, metric):
    if metric == "OUT":
        return store.out_degree(stop_id)
    if metric == "IN":
        return store.in_degree(stop_id)
    return reachable_count(store, stop_id)


def rank_stops(store, k, metric):
    """Return up to k (stop_id, value) rows: value desc, then id asc."""
    rows = []
    for stop_id in store.stop_ids():
        value = metric_value(store, stop_id, metric)
        rows.append((stop_id, value))
    rows.sort(key=lambda row: (-row[1], row[0]))
    limit = k if k < len(rows) else len(rows)
    return rows[:limit]


def format_rank(rows):
    lines = []
    for stop_id, value in rows:
        lines.append("RANK " + stop_id + " " + str(value))
    if len(lines) == 0:
        lines.append("NONE")
    return lines
