"""Predicate filtering, deterministic ordering and top-K squad queries."""

FIELDS = {
    "skill": lambda sniper: sniper["skill"],
    "stealth": lambda sniper: sniper["stealth"],
    "cleared": lambda sniper: sniper["cleared"],
}


def field_selector(name):
    selector = FIELDS.get(name)
    if selector is None:
        raise ValueError("range")
    return selector


def select_snipers(snipers, field, low, high, descending, limit):
    # Sort by id first so equal metric values keep a canonical tie-break.
    selector = field_selector(field)
    matches = [s for s in snipers if low <= selector(s) <= high]
    matches.sort(key=lambda s: s["id"])
    matches.sort(key=selector, reverse=descending)
    return len(matches), matches[:limit]


def leaderboard(snipers, field, limit):
    selector = field_selector(field)
    ordered = list(snipers)
    ordered.sort(key=lambda s: s["id"])
    ordered.sort(key=selector, reverse=True)
    return len(ordered), ordered[:limit]
