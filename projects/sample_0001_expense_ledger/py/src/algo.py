from models import Expense


def parse_pos_int(tok: str) -> int | None:
    if not tok:
        return None
    if tok[0] == "+":
        tok = tok[1:]
    if not tok or not tok.isdigit():
        return None
    val = int(tok)
    return val if val > 0 else None


def compute_range_stats(expenses: list[Expense], lo: int, hi: int) -> tuple[int, int, int, int]:
    count = 0
    total = 0
    lo_seen = 0
    hi_seen = 0
    for exp in expenses:
        if not exp.active:
            continue
        if exp.cents >= lo and exp.cents <= hi:
            if count == 0:
                lo_seen = exp.cents
                hi_seen = exp.cents
            else:
                if exp.cents < lo_seen:
                    lo_seen = exp.cents
                if exp.cents > hi_seen:
                    hi_seen = exp.cents
            count += 1
            total += exp.cents
    return (count, total, lo_seen, hi_seen)


def compute_summary_stats(expenses: list[Expense]) -> tuple[int, int, int, int, int] | None:
    vals: list[int] = []
    for exp in expenses:
        if exp.active:
            vals.append(exp.cents)
    n = len(vals)
    if n == 0:
        return None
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
    return (n, total, mean, median, outliers)


def rank_top_categories(cat_totals: dict[str, int], k: int) -> list[tuple[str, int]]:
    active: list[tuple[int, str]] = []
    for cat, spent in cat_totals.items():
        if spent > 0:
            active.append((spent, cat))
    if not active:
        return []
    active.sort(key=lambda pair: (-pair[0], pair[1]))
    limit = k if k < len(active) else len(active)
    result: list[tuple[str, int]] = []
    for i in range(0, limit):
        result.append((active[i][1], active[i][0]))
    return result
