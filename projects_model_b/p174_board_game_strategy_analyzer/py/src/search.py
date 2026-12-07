"""Predicate filtering and deterministic multi-key ranking."""
def rank_key(item):
    """Sort by descending rate, descending games, then ascending id."""
    return (-item["rate"], -item["games"], item["id"])
def ranked(items):
    """Return a newly sorted sequence without mutating input."""
    return sorted(items, key=rank_key)
def filter_items(items, archetype):
    """Select an archetype, or all records, already ordered."""
    chosen = items if archetype == "ALL" else [x for x in items if x["archetype"] == archetype]
    return ranked(chosen)
def count_items(items):
    """Count the candidate rows before ranking."""
    counter = 0
    for _ in items:
        counter += 1
    return counter
def top_k(items, k):
    """Return the strongest min(k, count) strategies."""
    return ranked(items)[:max(0, k)]
def row_text(item):
    """Canonical row shared by filters and rankings."""
    return f"{item['id']} rate={item['rate']} games={item['games']} wins={item['wins']}"
