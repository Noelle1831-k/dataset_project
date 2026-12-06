"""Aggregate statistics over the whole store and per category."""

def compute_stats(store):
    entries = store.entries_by_id()
    count = len(entries)
    if count == 0:
        return {
            "count": 0,
            "total": 0,
            "avg": 0,
            "max": 0,
            "min": 0,
            "median": 0,
            "cats": 0,
        }
    total = 0
    maximum = entries[0].minutes
    minimum = entries[0].minutes
    for entry in entries:
        total += entry.minutes
        if entry.minutes > maximum:
            maximum = entry.minutes
        if entry.minutes < minimum:
            minimum = entry.minutes
    ordered = [entry.minutes for entry in entries]
    ordered.sort()
    median = ordered[(count - 1) // 2]
    return {
        "count": count,
        "total": total,
        "avg": total // count,
        "max": maximum,
        "min": minimum,
        "median": median,
        "cats": len(store.categories()),
    }


def format_stats(stats):
    return (
        "STATS count={} total={} avg={} max={} min={} median={} cats={}".format(
            stats["count"],
            stats["total"],
            stats["avg"],
            stats["max"],
            stats["min"],
            stats["median"],
            stats["cats"],
        )
    )


def category_summary(store, category):
    count = 0
    total = 0
    for entry in store.entries_by_id():
        if entry.category != category:
            continue
        count += 1
        total += entry.minutes
    if count == 0:
        return None
    grand = store.total_minutes()
    share = 0
    if grand > 0:
        share = total * 10000 // grand
    return {
        "category": category,
        "count": count,
        "total": total,
        "avg": total // count,
        "share": share,
    }


def format_category(summary):
    return "CAT {} count={} total={} avg={} share={}".format(
        summary["category"],
        summary["count"],
        summary["total"],
        summary["avg"],
        summary["share"],
    )
