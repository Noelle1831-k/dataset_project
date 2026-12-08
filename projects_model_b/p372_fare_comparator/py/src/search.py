"""Predicate scans, deterministic ordering and leaderboard aggregation."""


def filter_quotes(quotes, mode, max_fare):
    """Return matching quote snapshots ordered by fare then provider."""
    rows = []
    for quote in quotes:
        if quote.mode == mode and quote.fare <= max_fare:
            rows.append(quote)
    rows.sort(key=lambda quote: (quote.fare, quote.provider, quote.route))
    return rows


def leaderboard(quotes, limit):
    """Count winning quotes per provider and return the top K."""
    wins = {}
    for quote in quotes:
        if quote.best:
            wins[quote.provider] = wins.get(quote.provider, 0) + 1
    rows = [(ident, count) for ident, count in wins.items()]
    rows.sort(key=lambda item: (-item[1], item[0]))
    return rows[:limit]


def statistics(quotes):
    """Compute integer-safe summary statistics over fare observations."""
    values = [quote.fare for quote in quotes]
    values.sort()
    count = len(values)
    if count == 0:
        return {"count": 0, "min": 0, "max": 0, "mean": 0,
                "median": 0, "p90": 0, "routes": 0}
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    p90 = values[((count - 1) * 90) // 100]
    routes = len({quote.route for quote in quotes})
    return {"count": count, "min": values[0], "max": values[-1],
            "mean": total // count, "median": median, "p90": p90,
            "routes": routes}
