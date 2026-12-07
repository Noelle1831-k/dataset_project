"""Statistical rollups and canonical report formatting."""
import domain


def percentile_nearest_rank(sorted_values, percent):
    """Return a nearest-rank percentile for a non-empty sorted list."""
    count = len(sorted_values)
    rank = (percent * count + 99) // 100
    index = rank - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return sorted_values[index]


def calculate(projects):
    """Build count, sum, floor mean, lower median, p90, and slow rollup."""
    totals = sorted(domain.estimate(project)[3] for project in projects)
    count = len(totals)
    if count == 0:
        return {
            "count": 0, "total": 0, "mean": 0,
            "median": 0, "p90": 0, "slow": 0,
        }
    total = sum(totals)
    median = totals[(count - 1) // 2]
    p90 = percentile_nearest_rank(totals, 90)
    slow = 0
    for value in totals:
        if domain.status_for(value) == "SLOW":
            slow += 1
    return {
        "count": count, "total": total, "mean": total // count,
        "median": median, "p90": p90, "slow": slow,
    }


def report_lines(projects):
    """Render one deterministic OK REPORT line."""
    stats = calculate(projects)
    return [
        "OK REPORT "
        f"count={stats['count']} total={stats['total']} mean={stats['mean']} "
        f"median={stats['median']} p90={stats['p90']} slow={stats['slow']}"
    ]
