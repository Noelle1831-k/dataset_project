"""Aggregate statistics: integer means, medians, totals and report rows."""

from ranking import best_worst


def total_clients(store):
    """Count every client record including deactivated ones."""
    return len(store.clients)


def total_capital(store):
    """Sum capital across all active clients."""
    total = 0
    for cl in store.clients:
        if cl.active:
            total += cl.capital
    return total


def mean_score(store):
    """Floor integer mean score over active clients, 0 when none."""
    total = 0
    count = 0
    for cl in store.clients:
        if not cl.active:
            continue
        total += cl.score
        count += 1
    if count == 0:
        return 0
    return total // count


def median_score(store):
    """Integer median of active scores; lower-middle for even counts."""
    scores = []
    for cl in store.clients:
        if cl.active:
            scores.append(cl.score)
    if not scores:
        return 0
    scores.sort()
    mid = len(scores) // 2
    if len(scores) % 2 == 1:
        return scores[mid]
    return (scores[mid - 1] + scores[mid]) // 2


def outlier_count(store):
    """Active clients deviating from the mean by more than 250 points."""
    if not store.clients:
        return 0
    avg = mean_score(store)
    hits = 0
    for cl in store.clients:
        if not cl.active:
            continue
        delta = cl.score - avg
        if delta < 0:
            delta = -delta
        if delta > 250:
            hits += 1
    return hits


def growth_projection(client, ticks):
    """Projected integer capital after the given tick count."""
    cap = client.capital
    n = 0
    while n < ticks:
        growth_bp = (client.alloc[2] + client.alloc[3]) * client.risk
        cap += cap * growth_bp // 1000000
        n += 1
    return cap


def stats_line(store):
    """Build the canonical STATS row with best/worst identifiers."""
    best, worst = best_worst(store)
    best_tok = "-" if best is None else str(best)
    worst_tok = "-" if worst is None else str(worst)
    return "STATS %d %d %d %d %d %d %s %s" % (
        total_clients(store),
        store.active_count(),
        mean_score(store),
        total_capital(store),
        store.wealth,
        store.tick,
        best_tok,
        worst_tok,
    )


def state_line(store):
    """Build the canonical STATE row describing the world snapshot."""
    return "STATE %d %d %d %d %d %d" % (
        store.tick,
        store.wealth,
        len(store.clients),
        store.active_count(),
        store.capacity,
        len(store.history),
    )
