from store import LedgerStore


def collect_active_categories(store: LedgerStore) -> list[tuple[int, str]]:
    active: list[tuple[int, str]] = []
    for cat, spent in store.cat_totals.items():
        if spent > 0:
            active.append((spent, cat))
    return active


def query_top_categories(store: LedgerStore, k: int) -> list[str]:
    active = collect_active_categories(store)
    if not active:
        return ["EMPTY"]
    active.sort(key=lambda pair: (-pair[0], pair[1]))
    limit = k if k < len(active) else len(active)
    out: list[str] = []
    for idx in range(0, limit):
        spent, cat = active[idx]
        out.append(f"TOP {idx + 1} {cat} {spent}")
    return out


def sorted_category_names(store: LedgerStore) -> list[str]:
    names: list[str] = []
    for cat, spent in store.cat_totals.items():
        if spent > 0:
            names.append(cat)
    names.sort()
    return names
