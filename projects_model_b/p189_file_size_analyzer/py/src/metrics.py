"""METRICS: exact integer statistics and canonical line renderers."""
from domain import describe


def _mean(total, count):
    if count == 0:
        return 0
    return total // count


def _median(sorted_sizes):
    n = len(sorted_sizes)
    if n == 0:
        return 0
    if n % 2 == 1:
        return sorted_sizes[n // 2]
    left = sorted_sizes[n // 2 - 1]
    right = sorted_sizes[n // 2]
    return (left + right) // 2


def _p90(sorted_sizes):
    n = len(sorted_sizes)
    if n == 0:
        return 0
    index = (9 * n + 9) // 10 - 1
    return sorted_sizes[index]


def summarize(records):
    """Compute count/total/mean/median/p90/max with floor arithmetic."""
    sizes = [record.size for record in records]
    sizes.sort()
    total = sum(sizes)
    count = len(sizes)
    maximum = sizes[-1] if sizes else 0
    return {"count": count, "total": total, "mean": _mean(total, count),
            "median": _median(sizes), "p90": _p90(sizes), "max": maximum}


def report_line(records):
    stats = summarize(records)
    return ("REPORT count={count} total={total} mean={mean} "
            "median={median} p90={p90} max={max}").format(**stats)


def render_filter(rows):
    lines = ["FILTER count={}".format(len(rows))]
    for record in rows:
        lines.append("ROW " + describe(record))
    return lines


def render_leaderboard(rows):
    lines = ["LEADERBOARD count={}".format(len(rows))]
    for rank, record in enumerate(rows, 1):
        lines.append("RANK={} {}".format(rank, describe(record)))
    return lines
