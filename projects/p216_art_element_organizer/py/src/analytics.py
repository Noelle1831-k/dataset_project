"""Integer aggregates, tag histograms, and report line construction."""

from query import filter_assets


def summarize(store, category="*"):
    assets = filter_assets(store, category, "*")
    total = 0
    minimum = 0
    maximum = 0
    tag_counts = {}
    for index, asset in enumerate(assets):
        total += asset.weight
        if index == 0 or asset.weight < minimum:
            minimum = asset.weight
        if index == 0 or asset.weight > maximum:
            maximum = asset.weight
        for tag in asset.tags:
            tag_counts[tag] = tag_counts.get(tag, 0) + 1
    count = len(assets)
    mean = total // count if count > 0 else 0
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "min": minimum,
        "max": maximum,
        "tags": tag_counts,
    }


def stats_lines(store, category="*"):
    report = summarize(store, category)
    lines = [
        "OK STATS %d %d %d %d %d"
        % (report["count"], report["total"], report["mean"], report["min"], report["max"])
    ]
    entries = sorted(report["tags"].items(), key=lambda pair: (-pair[1], pair[0]))
    for tag, amount in entries:
        lines.append("TAGCOUNT %s %d" % (tag, amount))
    return lines
