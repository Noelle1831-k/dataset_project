try:
    from .domain import DomainError
except ImportError:
    from domain import DomainError
try:
    from . import metrics
except ImportError:
    import metrics


def restaurant_scores(registry):
    """Aggregate sold units and revenue by restaurant."""
    scores = {}
    for user in registry.users.values():
        for item_id, qty in user.selections.items():
            item = registry.menu.get(item_id)
            if item is None:
                continue
            bucket = scores.setdefault(item.restaurant, [0, 0])
            bucket[0] += qty
            bucket[1] += item.price * qty
    return scores


def rank_restaurants(registry):
    """Stable three-key ranking: units, revenue, restaurant id."""
    scores = restaurant_scores(registry)
    return sorted(
        scores.items(),
        key=lambda entry: (-entry[1][0], -entry[1][1], entry[0]),
    )


def top_k(ranked, k):
    """Slice the leaderboard without mutating the ranked source."""
    return ranked[:k]


def filter_items(registry, max_price, min_prep):
    """Predicate/range scan over the catalog, sorted canonically."""
    matches = [
        item
        for item in registry.menu.values()
        if item.price <= max_price and item.prep >= min_prep
    ]
    return sorted(matches, key=lambda item: (item.price, item.item_id))


def leaderboard(registry, k):
    """Render the top restaurants plus whole-catalog price statistics."""
    rows = top_k(rank_restaurants(registry), k)
    if not rows:
        raise DomainError("EMPTY")
    catalog = filter_items(registry, 10000, 0)
    return metrics.render_leaderboard(rows, metrics.menu_stats(item.price for item in catalog))
