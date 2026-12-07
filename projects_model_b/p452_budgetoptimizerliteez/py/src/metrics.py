"""Statistical rollups and fixed-format REPORT rendering."""
from domain import OUTLIER_FLOOR, UNDER, NEAR, OVER, classify


def median(values):
    """Return the integer floor median, including the even-count average."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Return the nearest-rank 90th percentile using integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10 - 1
    if rank < 0:
        rank = 0
    return ordered[rank]


def report_lines(repo):
    """Build the complete deterministic report for active budgets."""
    active = repo.active()
    if not active:
        return [
            "OK REPORT",
            "TOTAL limit=0 spent=0 usage_bp=0",
            "MEAN usage_bp=0",
            "MEDIAN usage_bp=0",
            "P90 usage_bp=0",
            "OUTLIERS count=0",
            "STATUS under=0 near=0 over=0",
            "TOP id=- usage_bp=0 limit=0",
        ]
    limit_total = sum(budget.limit for budget in active)
    spent_total = sum(budget.spent for budget in active)
    usages = []
    counts = {UNDER: 0, NEAR: 0, OVER: 0}
    for budget in active:
        bp, state = classify(budget)
        usages.append(bp)
        counts[state] += 1
    aggregate = (spent_total * 10000) // limit_total
    mean = sum(usages) // len(usages)
    outliers = sum(1 for bp in usages if bp >= OUTLIER_FLOOR)
    best = sorted(active, key=lambda item: (-classify(item)[0], item.id))[0]
    best_bp, _ = classify(best)
    return [
        "OK REPORT",
        f"TOTAL limit={limit_total} spent={spent_total} usage_bp={aggregate}",
        f"MEAN usage_bp={mean}",
        f"MEDIAN usage_bp={median(usages)}",
        f"P90 usage_bp={percentile90(usages)}",
        f"OUTLIERS count={outliers}",
        f"STATUS under={counts[UNDER]} near={counts[NEAR]} over={counts[OVER]}",
        f"TOP id={best.id} usage_bp={best_bp} limit={best.limit}",
    ]
