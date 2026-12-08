"""Predicate filtering, deterministic ordering and top-K selection."""

from domain import PRODUCTS, score_of


def matches(client, risk, min_budget, max_budget, product):
    """Evaluate one client against optional inclusive predicates."""
    if risk is not None and client.risk != risk:
        return False
    if min_budget is not None and client.budget < min_budget:
        return False
    if max_budget is not None and client.budget > max_budget:
        return False
    if product is not None and client.allocations.get(product, 0) <= 0:
        return False
    return True


def sort_key(client, mode):
    """Multi-key ordering: ID asc, budget/score desc then ID asc."""
    if mode == "budget":
        return (-client.budget, client.cid)
    if mode == "score":
        return (-score_of(client), client.cid)
    return (client.cid,)


def filter_clients(registry, risk=None, min_budget=None, max_budget=None,
                   product=None, sort="id", limit=None):
    """Return matching clients in canonical order, optionally truncated."""
    rows = []
    for client in registry.ordered():
        if matches(client, risk, min_budget, max_budget, product):
            rows.append(client)
    rows.sort(key=lambda client: sort_key(client, sort))
    if limit is not None and len(rows) > limit:
        rows = rows[:limit]
    return rows


def top_clients(registry, k):
    """Top-K by score descending, ID ascending."""
    rows = list(registry.ordered())
    rows.sort(key=lambda client: (-score_of(client), client.cid))
    return rows[:k]
