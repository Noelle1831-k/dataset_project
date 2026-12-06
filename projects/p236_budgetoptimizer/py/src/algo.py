"""Algorithmic helpers: greedy cut planning, ranking, and aggregation."""


def rank_expenses(entries):
    """Return expense entries sorted by value desc then id asc."""
    ordered = sorted(entries, key=lambda e: (-e.cents, e.id))
    return ordered


def greedy_cut(entries, target):
    """Minimal-count selection whose total >= target (greedy on largest first)."""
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
        for e in pool:
            max_cut += e.cents
        return None, max_cut
    return chosen, acc


def aggregate(expenses, key_fn, kind_only=None):
    """Sum cents per key -> dict (optionally restricted to one row kind)."""
    totals = {}
    for e in expenses:
        if kind_only is not None and e.kind != kind_only:
            continue
        k = key_fn(e)
        if k not in totals:
            totals[k] = 0
        totals[k] += e.cents
    return totals


def top_categories(totals, n):
    """Top-n categories by total desc, name asc."""
    items = sorted(totals.items(), key=lambda kv: (-kv[1], kv[0]))
    return items[:n]


def balance_stats(entries):
    if not entries:
        return 0, 0, 0.0
    mn = min(e.cents for e in entries)
    mx = max(e.cents for e in entries)
    total = sum(e.cents for e in entries)
    avg = total / float(len(entries))
    return mn, mx, avg


def binary_lookup(sorted_ids, target):
    """Binary search over sorted ids; returns index or -1."""
    lo = 0
    hi = len(sorted_ids) - 1
    while lo <= hi:
        mid = (lo + hi) // 2
        if sorted_ids[mid] == target:
            return mid
        elif sorted_ids[mid] < target:
            lo = mid + 1
        else:
            hi = mid - 1
    return -1
