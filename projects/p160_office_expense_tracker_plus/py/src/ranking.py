"""Deterministic multi-key ranking helpers."""

MAX_TOP = 100


def sort_key(item):
    return (-item["amount"], item["id"])


def rank_all(store):
    items = list(store.expenses.values())
    items.sort(key=sort_key)
    return items


def top_expenses(store, k):
    if k <= 0:
        return []
    ranked = rank_all(store)
    limit = k
    if limit > len(ranked):
        limit = len(ranked)
    selected = []
    index = 0
    while index < limit:
        selected.append(ranked[index])
        index += 1
    return selected


def rank_category(store, category):
    import query

    items = query.category_expenses(store, category)
    items.sort(key=sort_key)
    return items
