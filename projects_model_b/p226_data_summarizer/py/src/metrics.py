"""Integer statistical rollups and canonical summary output formatting."""

from domain import MAX_VALUE, require_token
from lexer import parse_options


def numeric_stats(records):
    """Compute count, extrema, sum, mean, median, and smallest-tie mode."""
    values = sorted(record.value for record in records)
    if not values:
        return {"count": 0, "min": 0, "max": 0, "range": 0,
                "sum": 0, "mean": 0, "median": 0, "mode": 0}
    count = len(values)
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    counts = {}
    for value in values:
        counts[value] = counts.get(value, 0) + 1
    mode = values[0]
    best = counts[mode]
    for value in sorted(counts):
        if counts[value] > best:
            mode, best = value, counts[value]
    return {"count": count, "min": values[0], "max": values[-1],
            "range": values[-1] - values[0], "sum": total,
            "mean": total // count, "median": median, "mode": mode}


def _summary_records(registry, args):
    options = parse_options(args, {"group", "tag"})
    group = require_token(options["group"], "BAD_GROUP") if "group" in options else None
    tag = require_token(options["tag"], "BAD_TAG") if "tag" in options else None
    chosen = []
    for record in registry.ordered():
        if group is not None and record.group != group:
            continue
        if tag is not None and record.tag != tag:
            continue
        chosen.append(record)
    return chosen


def summary_lines(registry, args):
    """Render an overall summary plus per-group and per-tag distributions."""
    records = _summary_records(registry, args)
    stats = numeric_stats(records)
    lines = ["SUMMARY count=%d min=%d max=%d range=%d mean=%d median=%d mode=%d" % (
        stats["count"], stats["min"], stats["max"], stats["range"],
        stats["mean"], stats["median"], stats["mode"]
    )]
    group_names = sorted({record.group for record in records})
    for name in group_names:
        subset = [record for record in records if record.group == name]
        group_stats = numeric_stats(subset)
        lines.append("GROUP name=%s count=%d mean=%d median=%d mode=%d" % (
            name, group_stats["count"], group_stats["mean"],
            group_stats["median"], group_stats["mode"]
        ))
    tag_names = sorted({record.tag for record in records})
    for name in tag_names:
        count = sum(1 for record in records if record.tag == name)
        share = count * 10_000 // len(records) if records else 0
        lines.append("TAG name=%s count=%d share_bp=%d" % (name, count, share))
    lines.append("END groups=%d tags=%d" % (len(group_names), len(tag_names)))
    return lines
