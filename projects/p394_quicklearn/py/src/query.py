"""Predicate matching and range scans over the card library."""

def matches_category(card, category):
    """A star category matches every card; otherwise require an exact match."""
    if category is None or category == "*":
        return True
    return card.category == category


def matches_score(card, min_score):
    """Inclusive lower bound on the quality score."""
    if min_score is None:
        return True
    return card.score >= min_score


def select(store, category, min_score):
    """Collect every card satisfying both predicates, in insertion order."""
    picked = []
    for card in store.cards:
        if not matches_category(card, category):
            continue
        if not matches_score(card, min_score):
            continue
        picked.append(card)
    return picked


def distinct_categories(store):
    """Sorted unique category names present in the library."""
    seen = {}
    for card in store.cards:
        seen[card.category] = True
    names = []
    for name in seen:
        names.append(name)
    names.sort()
    return names


def cards_in_category(store, category):
    """Exact-category scan helper used for per-category aggregates."""
    return select(store, category, 0)
