"""Deterministic ranking, greedy cut planning, and tie-breaking."""


def rank_expenses(entries):
    """Expense rows by value desc, then ascending id."""
    ordered = sorted(entries, key=lambda entry: (-entry.cents, entry.id))
    return ordered


def greedy_cut(entries, target):
    """Pick the fewest largest rows whose total reaches target."""
    pool = rank_expenses(entries)
    chosen = []
    acc = 0
    idx = 0
    while idx < len(pool):
        cand = pool[idx]
        idx += 1
        if cand.cents <= 0:
            continue
        chosen.append(cand)
        acc += cand.cents
        if acc >= target:
            break
    if acc < target:
        max_cut = 0
        for entry in pool:
            max_cut += entry.cents
        return None, max_cut
    return chosen, acc


def top_categories(totals, n):
    """Top-n categories by spend desc, name asc for stable ties."""
    items = sorted(totals.items(), key=lambda kv: (-kv[1], kv[0]))
    return items[:n]
