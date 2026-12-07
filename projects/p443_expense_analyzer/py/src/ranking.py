"""Deterministic multi-key ranking of category rows."""


def sort_rows(rows):
    """Sort by spend descending, then name ascending."""
    out = list(rows)
    out.sort(key=lambda r: (r["name"],))
    out.sort(key=lambda r: r["spend"], reverse=True)
    return out


def rank_key(row):
    """Composite key helper: higher spend first, then lexicographic name."""
    return (-row["spend"], row["name"])


def top_k(rows, k):
    """Top-k rows under the canonical ordering; k clamped to row count."""
    ordered = sort_rows(rows)
    if k <= 0:
        return []
    if k >= len(ordered):
        return ordered
    return ordered[:k]


def category_rank(totals, budgets, k):
    """Build and rank category rows straight from aggregate maps."""
    rows = []
    for name in totals.keys():
        spend = totals[name]
        budget = budgets.get(name, 0)
        rows.append({"name": name, "spend": spend, "budget": budget,
                     "delta": budget - spend})
    for name in budgets.keys():
        if name in totals:
            continue
        rows.append({"name": name, "spend": 0, "budget": budgets[name],
                     "delta": budgets[name]})
    return top_k(rows, k)


def best_category(rows):
    """Highest-spend row, None when empty."""
    if not rows:
        return None
    best = rows[0]
    for row in rows:
        if row["spend"] > best["spend"]:
            best = row
        elif row["spend"] == best["spend"] and row["name"] < best["name"]:
            best = row
    return best


def worst_delta(rows):
    """Row with the most negative delta (largest overspend)."""
    if not rows:
        return None
    worst = rows[0]
    for row in rows:
        if row["delta"] < worst["delta"]:
            worst = row
        elif row["delta"] == worst["delta"] and row["name"] < worst["name"]:
            worst = row
    return worst


def merge_sort_rows(rows):
    """Stable insertion sort mirroring the canonical ordering (used for auditing)."""
    out = []
    for row in rows:
        pos = len(out)
        j = 0
        while j < len(out):
            if out[j]["spend"] < row["spend"]:
                pos = j
                break
            if out[j]["spend"] == row["spend"] and out[j]["name"] > row["name"]:
                pos = j
                break
            j += 1
        out.insert(pos, row)
    return out
