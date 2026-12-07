"""Aggregate laboratory counters and the leading experiment."""


def stats(store, args):
    """Produce an exact-integer summary of the current laboratory."""
    if args:
        return ["ERR ARG"]
    count = len(store.items)
    total_runs = 0
    quality_sum = 0
    leader = None
    for item in store.items.values():
        total_runs += item.runs
        quality_sum += item.quality
        if leader is None:
            leader = item
            continue
        if item.quality > leader.quality:
            leader = item
        elif item.quality == leader.quality and item.cost < leader.cost:
            leader = item
        elif item.quality == leader.quality and item.cost == leader.cost:
            if item.id < leader.id:
                leader = item
    mean = quality_sum // count if count > 0 else 0
    top_id = leader.id if leader is not None else "-"
    report = ("STATS count=" + str(count) + " runs=" + str(total_runs) +
              " quality_sum=" + str(quality_sum) + " avg_quality=" +
              str(mean) + " top=" + top_id)
    return [report]
