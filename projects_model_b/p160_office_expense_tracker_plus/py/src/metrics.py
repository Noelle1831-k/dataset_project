"""Integer statistical rollups and canonical report rendering."""

from domain import UNSET_BUDGET, budget_label
from search import category_rows


def expense_stats(items):
    """Compute count, total, floor mean, lower median, and nearest-rank p90."""
    values = sorted(item.amount_cents for item in items)
    count = len(values)
    if count == 0:
        return (0, 0, 0, 0, 0)
    total = sum(values)
    mean = total // count
    median = values[count // 2]
    rank = (90 * count + 99) // 100
    p90 = values[rank - 1]
    return (count, total, mean, median, p90)


def render_filter(items):
    """Render a filter result header followed by amount-desc rows."""
    total = sum(item.amount_cents for item in items)
    lines = [f"FILTER count={len(items)} total_cents={total}"]
    for item in items:
        lines.append(f"EXPENSE id={item.expense_id} category={item.category} amount_cents={item.amount_cents}")
    return lines


def render_stats(scope, items, limit_cents):
    """Render a single-scope statistical summary."""
    count, total, mean, median, p90 = expense_stats(items)
    over = 1 if scope != "*" and limit_cents != UNSET_BUDGET and total > limit_cents else 0
    return (f"STATS category={scope} count={count} total_cents={total} "
            f"mean_cents={mean} median_cents={median} p90_cents={p90} over_budget={over}")


def render_top(rows):
    """Render a ranked spending leaderboard."""
    lines = [f"TOP k={len(rows)}"]
    for index, (name, total, count) in enumerate(rows, start=1):
        lines.append(f"RANK {index} category={name} total_cents={total} count={count}")
    return lines


def render_categories(registry):
    """Render union-of-category budget and spend status."""
    rows = category_rows(registry)
    lines = [f"CATEGORIES count={len(rows)}"]
    for name, spend, budget, over in rows:
        lines.append(f"CATEGORY name={name} spend_cents={spend} "
                     f"budget_cents={budget_label(budget)} over_budget={over}")
    return lines
