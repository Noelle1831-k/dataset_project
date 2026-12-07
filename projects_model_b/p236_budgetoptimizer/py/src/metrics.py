"""Statistical rollups, advice triggers and canonical output formatters."""

from domain import ADVICE_LIMIT, util_bp


def median(values):
    """Integer median; even counts average the middle pair with floor divide."""
    if not values:
        return 0
    size = len(values)
    if size % 2 == 1:
        return values[size // 2]
    return (values[size // 2 - 1] + values[size // 2]) // 2


def percentile(values, pct):
    """Nearest-rank percentile over an already sorted integer list."""
    if not values:
        return 0
    index = ((len(values) - 1) * pct) // 100
    return values[index]


def format_row(category):
    """Render one category as a canonical FILTER row."""
    return "ROW name=%s budget=%d spent=%d util=%d status=%s count=%d" % (
        category.name,
        category.budget,
        category.spent,
        category.util(),
        category.status(),
        category.count,
    )


def rank_line(position, category, value):
    """Render one leaderboard position."""
    return "RANK %d name=%s value=%d spent=%d budget=%d util=%d" % (
        position,
        category.name,
        value,
        category.spent,
        category.budget,
        category.util(),
    )


def build_report(engine):
    """Build the aggregate REPORT block including capped ADVICE rows."""
    repo = engine.repo
    budgets = repo.budgets()
    budget_total = repo.total_budget()
    spent_total = repo.total_spent()
    lines = [
        "REPORT cats=%d income=%d budget=%d spent=%d remaining=%d util=%d median=%d p90=%d over=%d"
        % (
            repo.count(),
            engine.income,
            budget_total,
            spent_total,
            engine.income - spent_total,
            util_bp(spent_total, budget_total),
            median(budgets),
            percentile(budgets, 90),
            repo.over_count(),
        )
    ]
    over = [item for item in repo.data.values() if item.overspend() > 0]
    over.sort(key=lambda item: (-item.overspend(), item.name))
    for item in over[:ADVICE_LIMIT]:
        lines.append(
            "ADVICE name=%s overspend=%d cut=%d"
            % (item.name, item.overspend(), item.overspend())
        )
    return lines
