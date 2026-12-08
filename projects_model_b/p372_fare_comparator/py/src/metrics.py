"""Stable text formatters for quote, filter, leaderboard and report output."""


def render_quote_lines(batch, ranked):
    """Render a fresh comparison with a highlighted winner."""
    best_fare, best_provider = ranked[0]
    lines = ["BEST provider=" + best_provider.ident + " fare=" + str(best_fare)]
    for rank, quote in enumerate(batch, 1):
        line = "RANK " + str(rank) + " provider=" + quote.provider
        line += " mode=" + quote.mode + " fare=" + str(quote.fare)
        lines.append(line)
    return lines


def render_rollback(undone, remaining):
    """Render a rollback acknowledgement."""
    return "OK rolled_back=" + str(undone) + " remaining=" + str(remaining)


def render_filter(rows):
    """Render matching historical quotes or the empty marker."""
    if not rows:
        return ["EMPTY"]
    lines = ["MATCH " + str(len(rows))]
    for quote in rows:
        line = "QUOTE route=" + quote.route + " provider=" + quote.provider
        line += " mode=" + quote.mode + " fare=" + str(quote.fare)
        lines.append(line)
    return lines


def render_leaderboard(rows):
    """Render provider win counts in rank order."""
    if not rows:
        return ["EMPTY"]
    lines = []
    for rank, item in enumerate(rows, 1):
        ident, wins = item
        lines.append("RANK " + str(rank) + " provider=" + ident + " wins=" + str(wins))
    return lines


def render_report(stats, provider_count):
    """Render integer summary metrics in a fixed field order."""
    if stats["count"] == 0:
        return ["EMPTY", "PROVIDERS " + str(provider_count)]
    keys = ("count", "min", "max", "mean", "median", "p90")
    labels = ("COUNT", "MIN", "MAX", "MEAN", "MEDIAN", "P90")
    lines = [label + " " + str(stats[key]) for label, key in zip(labels, keys)]
    lines.append("ROUTES " + str(stats["routes"]))
    lines.append("PROVIDERS " + str(provider_count))
    return lines
