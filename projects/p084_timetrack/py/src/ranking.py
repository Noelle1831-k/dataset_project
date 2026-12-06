"""Deterministic multi-key ranking and top-K selection."""

def rank_key(entry):
    """Minutes descending, then category ascending, then ID ascending."""
    return (-entry.minutes, entry.category, entry.entry_id)


def collect_pool(store, category):
    pool = []
    for entry in store.entries_by_id():
        if category is not None and entry.category != category:
            continue
        pool.append(entry)
    return pool


def select_top(store, limit, category):
    """Sort the filtered pool and return at most limit leading rows."""
    pool = collect_pool(store, category)
    pool.sort(key=rank_key)
    if limit <= 0:
        return []
    if len(pool) > limit:
        return pool[:limit]
    return pool


def rank_label(position):
    return str(position + 1)
