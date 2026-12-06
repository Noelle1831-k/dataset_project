from ranking import sorted_category_names
from store import LedgerStore


def compute_summary_lines(store: LedgerStore) -> list[str]:
    out = [f"TOTAL {store.total_cents} COUNT {store.active_count}"]
    names = sorted_category_names(store)
    for cat in names:
        spent = store.cat_totals[cat]
        bstr = str(store.budgets[cat]) if cat in store.budgets else "NONE"
        out.append(f"CAT {cat} {spent} {bstr}")
    return out


def compute_stats_lines(store: LedgerStore) -> list[str]:
    vals: list[int] = []
    for exp in store.expenses:
        if exp.active:
            vals.append(exp.cents)
    n = len(vals)
    if n == 0:
        return ["EMPTY"]
    vals.sort()
    total = sum(vals)
    mean = total // n
    mid = n // 2
    if n % 2 == 1:
        median = vals[mid]
    else:
        median = (vals[mid - 1] + vals[mid]) // 2
    threshold = mean * 2
    outliers = 0
    idx = 0
    while idx < n:
        if vals[idx] > threshold:
            outliers += 1
        idx += 1
    return [f"STATS {n} {total} {mean} {median} {outliers}"]
