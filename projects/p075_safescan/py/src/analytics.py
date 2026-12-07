"""Aggregate security statistics: totals, integer mean, median and peak."""

def summarize(store):
    rows = store.sorted_items()
    count = len(rows)
    scanned = 0
    tampered = 0
    total = 0
    peak = 0
    scores = []
    for item in rows:
        if item["status"] == "SCANNED":
            scanned += 1
        if item["tampered"]:
            tampered += 1
        total += item["score"]
        scores.append(item["score"])
        if item["score"] > peak:
            peak = item["score"]
    average = 0
    if count > 0:
        average = total // count
    return {
        "count": count,
        "scanned": scanned,
        "alerts": store.alerts,
        "tampered": tampered,
        "threshold": store.threshold,
        "avg": average,
        "median": median_of(scores),
        "max": peak,
        "undo": len(store.history),
    }


def median_of(scores):
    size = len(scores)
    if size == 0:
        return 0
    ordered = sorted(scores)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def cmd_stats(tokens, store):
    if len(tokens) != 0:
        return "ERR SYNTAX"
    stats = summarize(store)
    return (
        "STATS count=%d scanned=%d alerts=%d tampered=%d threshold=%d "
        "avg=%d median=%d max=%d undo=%d"
        % (
            stats["count"],
            stats["scanned"],
            stats["alerts"],
            stats["tampered"],
            stats["threshold"],
            stats["avg"],
            stats["median"],
            stats["max"],
            stats["undo"],
        )
    )
