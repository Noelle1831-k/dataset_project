"""Predicate filtering, inclusive range scans and multi-key leaderboards."""
KEY_FIELDS = ("score", "troops", "gold")


class SearchError(Exception):
    """Query failures such as an empty registry or an empty match set."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def key_value(kingdom, field):
    """Derive the integer sort key requested by the caller."""
    if field == "score":
        return kingdom.score()
    if field == "troops":
        return kingdom.troops
    if field == "gold":
        return kingdom.gold
    raise SearchError("RANGE")


def scan_range(kingdoms, field, low, high):
    """Inclusive range scan: every kingdom whose key falls in [low, high]."""
    hits = []
    for kingdom in kingdoms:
        value = key_value(kingdom, field)
        if value >= low and value <= high:
            hits.append(kingdom)
    return hits


def rank_order(kingdoms, field):
    """Descending key order, ascending kingdom id as the deterministic tie-break."""
    return sorted(kingdoms, key=lambda item: (-key_value(item, field), item.kid))


def leaderboard(registry, field, k, low, high):
    """Render top-K as `RANK pos id house key` lines plus an END marker."""
    if registry.size() == 0:
        raise SearchError("EMPTY")
    pool = scan_range(registry.all(), field, low, high)
    if not pool:
        raise SearchError("EMPTY")
    ordered = rank_order(pool, field)
    top = ordered[:k]
    lines = []
    for pos in range(len(top)):
        kingdom = top[pos]
        lines.append("RANK %d %s %s %d"
                     % (pos + 1, kingdom.kid, kingdom.house, key_value(kingdom, field)))
    lines.append("END RANK count=%d" % len(top))
    return lines


def best_kingdom(kingdoms):
    """Highest score with an id tie-break; None for an empty realm set."""
    best = None
    for kingdom in kingdoms:
        if best is None or kingdom.score() > best.score():
            best = kingdom
        elif kingdom.score() == best.score() and kingdom.kid < best.kid:
            best = kingdom
    return best
