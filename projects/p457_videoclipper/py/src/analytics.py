def stats_values(store):
    values = store.live_durations()
    count = len(values)
    if count == 0:
        return {
            "count": 0, "total": 0, "mean": 0,
            "median": 0, "min": 0, "max": 0,
        }
    total = 0
    for value in values:
        total += value
    ordered = sorted(values)
    smallest = ordered[0]
    largest = ordered[count - 1]
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    return {
        "count": count, "total": total, "mean": mean,
        "median": median, "min": smallest, "max": largest,
    }


def stats_line(store):
    stats = stats_values(store)
    return "STATS count={} total={} mean={} median={} min={} max={}".format(
        stats["count"], stats["total"], stats["mean"],
        stats["median"], stats["min"], stats["max"]
    )
