"""Predicate filtering and deterministic multi-key ordering."""

def matches(hero, kind, min_score):
    """Evaluate the FILTER predicate for one hero."""
    if hero.score < min_score:
        return False
    if kind == "active":
        return hero.alive()
    if kind == "fallen":
        return not hero.alive()
    return True


def order_key(hero):
    """Score descending, kills descending, identifier ascending."""
    return (-hero.score, -hero.kills, hero.hero_id)


def order_heroes(heroes):
    return sorted(heroes, key=order_key)


def filter_heroes(heroes, kind, min_score):
    chosen = []
    for hero in heroes:
        if matches(hero, kind, min_score):
            chosen.append(hero)
    return order_heroes(chosen)


def top_k(heroes, limit):
    """Return at most `limit` heroes from the front of the ordering."""
    ordered = order_heroes(list(heroes))
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]
