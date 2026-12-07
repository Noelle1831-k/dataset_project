"""Statistical rollups, budget alerts and canonical report formatters."""

from ops import budget_alert
from search import category_expenses, category_ranks, ranked_expenses, top_total


class MetricsCalculator:
    """Computes integer summaries without floating-point rounding."""

    def __init__(self, registry):
        self.registry = registry

    def summary(self):
        """Render category overview, grand totals, tips and category ranks."""
        lines = []
        spent_total = 0
        budget_total = 0
        for name in self.registry.names():
            view = budget_alert(self.registry, name)
            spent_total += view["spent"]
            if view["limit"] is not None:
                budget_total += view["limit"]
                budget_text = str(view["limit"])
            else:
                budget_text = "none"
            lines.append(
                f"CATEGORY {name} spent={view['spent']} budget={budget_text} "
                f"used_bps={view['used_bps']} status={view['status']}"
            )
        remaining = budget_total - spent_total
        lines.append(
            f"TOTAL spent={spent_total} budget={budget_total} remaining={remaining} "
            f"entries={self.registry.size()} categories={len(self.registry.names())}"
        )
        for name in self.registry.names():
            view = budget_alert(self.registry, name)
            if view["status"] == "OVER":
                lines.append(f"ALERT {name} over={view['over']}")
                lines.append(f"TIP {name} trim={view['over']}")
        for rank, row in enumerate(category_ranks(self.registry), start=1):
            lines.append(f"RANK {rank} {row[0]} {row[1]}")
        return lines

    def category(self, category):
        """Render exact count, mean, median, p90 and max for a category."""
        values = []
        for expense in category_expenses(self.registry, category):
            values.append(expense.amount)
        values.sort()
        total = sum(values)
        count = len(values)
        mean = total // count if count else 0
        median = 0
        if count:
            median = values[count // 2]
            if count % 2 == 0:
                median = (values[count // 2 - 1] + median) // 2
        p90 = 0
        if count:
            index = max(0, (9 * count + 9) // 10 - 1)
            p90 = values[index]
        maximum = values[-1] if count else 0
        lines = [
            f"CATEGORY {category} spent={total} count={count} mean={mean} "
            f"median={median} p90={p90} max={maximum}"
        ]
        for expense in category_expenses(self.registry, category):
            lines.append(
                f"EXPENSE {expense.ident} {expense.amount} {expense.day} {expense.category}"
            )
        return lines


def render_top(registry, limit):
    """Render the global leaderboard and selected-total footer."""
    selected = ranked_expenses(registry, limit)
    lines = []
    for rank, expense in enumerate(selected, start=1):
        lines.append(
            f"TOP {rank} {expense.ident} {expense.amount} {expense.category} {expense.day}"
        )
    lines.append(f"TOPN total={top_total(selected)} count={len(selected)}")
    return lines
