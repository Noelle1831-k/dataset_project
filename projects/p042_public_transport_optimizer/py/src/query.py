"""Journey planning by layered relaxation plus departure filtering."""

CRITERIA = ("TIME", "FARE", "DIST")


def order_key(criterion, totals):
    """Reorder (minutes, fare, dist, hops) into the active lexicographic key."""
    minutes, fare, dist, hops = totals
    if criterion == "FARE":
        return (fare, minutes, dist, hops)
    if criterion == "DIST":
        return (dist, minutes, fare, hops)
    return (minutes, fare, dist, hops)


def path_less(left, right):
    """Element-wise route-id comparison, shorter sequence first on a prefix."""
    limit = len(left) if len(left) < len(right) else len(right)
    for index in range(limit):
        if left[index] != right[index]:
            return left[index] < right[index]
    return len(left) < len(right)


def better(criterion, totals, path, other_totals, other_path):
    left = order_key(criterion, totals)
    right = order_key(criterion, other_totals)
    if left != right:
        return left < right
    return path_less(path, other_path)


def plan_journey(store, src, dst, criterion, max_hops):
    """Return (totals, path) for the optimal journey, or None if unreachable."""
    layers = [{src: ((0, 0, 0, 0), [])}]
    hop = 1
    while hop <= max_hops:
        previous = layers[hop - 1]
        current = {}
        for route_id in store.route_ids():
            route = store.routes[route_id]
            base = previous.get(route["from"])
            if base is None:
                continue
            base_totals, base_path = base
            totals = (
                base_totals[0] + route["minutes"],
                base_totals[1] + route["fare"],
                base_totals[2] + route["dist"],
                hop,
            )
            path = base_path + [route_id]
            seen = current.get(route["to"])
            if seen is None or better(criterion, totals, path, seen[0], seen[1]):
                current[route["to"]] = (totals, path)
        layers.append(current)
        hop += 1
    best = None
    hop = 0
    while hop <= max_hops:
        state = layers[hop].get(dst)
        if state is not None:
            if best is None or better(criterion, state[0], state[1], best[0], best[1]):
                best = state
        hop += 1
    return best


def departures(store, stop_id, max_minutes):
    """List outgoing routes within the time bound, sorted deterministically."""
    rows = []
    for route_id in store.route_ids():
        route = store.routes[route_id]
        if route["from"] != stop_id:
            continue
        if route["minutes"] > max_minutes:
            continue
        rows.append((route["minutes"], route["fare"], route_id, route["to"], route["dist"]))
    rows.sort(key=lambda row: (row[0], row[1], row[2]))
    return rows
