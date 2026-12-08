"""Statistical rollups and canonical reply-line formatters."""

import search
from domain import trunc_div


def compute_stats(dataset):
    """Exact integer distribution summary for a non-empty dataset."""
    values = sorted(dataset.values)
    count = len(values)
    total = 0
    for value in values:
        total += value
    counts = {}
    for value in values:
        counts[value] = counts.get(value, 0) + 1
    mode = values[0]
    best = 0
    for value in sorted(counts):
        current = counts[value]
        if current > best:
            best = current
            mode = value
    mean100 = trunc_div(total * 100, count)
    if count % 2 == 1:
        median100 = values[count // 2] * 100
    else:
        pair = values[count // 2 - 1] + values[count // 2]
        median100 = trunc_div(pair * 100, 2)
    smallest, largest = search.extreme_values(dataset)
    return {
        "n": count,
        "distinct": len(counts),
        "sum": total,
        "mean100": mean100,
        "median100": median100,
        "mode": mode,
        "min": smallest,
        "max": largest,
    }


def fmt_register(ds_id, label):
    return "OK REGISTER ds={} label={}".format(ds_id, label)


def fmt_add(ds_id, value, total):
    return "OK ADD ds={} value={} n={}".format(ds_id, value, total)


def fmt_freq(dataset, rows):
    lines = ["FREQ ds={} rows={}".format(dataset.ds_id, len(rows))]
    for value, count in rows:
        lines.append("ROW value={} count={}".format(value, count))
    return lines


def fmt_leaderboard(dataset, rows, limit):
    total = dataset.count()
    lines = ["LEADERBOARD ds={} k={}".format(dataset.ds_id, limit)]
    rank = 1
    for value, count in rows:
        share = trunc_div(count * 10000, total)
        lines.append(
            "RANK rank={} value={} count={} share10000={}".format(
                rank, value, count, share
            )
        )
        rank += 1
    return lines


def fmt_stats(dataset, summary):
    return (
        "STATS ds={} n={} distinct={} sum={} mean100={} median100={} "
        "mode={} min={} max={}"
    ).format(
        dataset.ds_id,
        summary["n"],
        summary["distinct"],
        summary["sum"],
        summary["mean100"],
        summary["median100"],
        summary["mode"],
        summary["min"],
        summary["max"],
    )


def fmt_filter(dataset, low, high, scan):
    total = dataset.count()
    ratio = trunc_div(scan["inside"] * 10000, total)
    return (
        "FILTER ds={} lo={} hi={} in={} below={} above={} ratio10000={}"
    ).format(
        dataset.ds_id,
        low,
        high,
        scan["inside"],
        scan["below"],
        scan["above"],
        ratio,
    )


def fmt_inspect(dataset, revision, depth, last_op):
    return (
        "INSPECT ds={} label={} n={} distinct={} created={} version={} "
        "journal={} last={}"
    ).format(
        dataset.ds_id,
        dataset.label,
        dataset.count(),
        dataset.distinct(),
        dataset.created,
        revision,
        depth,
        last_op,
    )


def fmt_rollback(undone, revision):
    return "ROLLBACK undone={} version={}".format(undone, revision)
