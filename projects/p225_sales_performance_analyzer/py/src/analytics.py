"""Integer aggregate statistics, median selection and STATS rendering."""

from parser import expect_range, parse_region


def integer_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def lower_median(sorted_amounts, count):
    if count <= 0:
        return 0
    index = (count - 1) // 2
    return sorted_amounts[index]


def compute_stats(store, region):
    count = 0
    total = 0
    units = 0
    top = None
    bottom = None
    amounts = []
    reps = set()
    for rid in store.ids_sorted():
        rec = store.records[rid]
        if region is not None and rec["region"] != region:
            continue
        count += 1
        total += rec["amount"]
        units += rec["units"]
        amounts.append(rec["amount"])
        reps.add(rec["rep"])
        if top is None or rec["amount"] > top:
            top = rec["amount"]
        if bottom is None or rec["amount"] < bottom:
            bottom = rec["amount"]
    amounts.sort()
    median = lower_median(amounts, count)
    mean = integer_mean(total, count)
    if top is None:
        top = 0
    if bottom is None:
        bottom = 0
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "max": top,
        "min": bottom,
        "units": units,
        "reps": len(reps),
    }


def render_stats(stats):
    parts = [
        "STATS " + str(stats["count"]),
        "total=" + str(stats["total"]),
        "mean=" + str(stats["mean"]),
        "median=" + str(stats["median"]),
        "max=" + str(stats["max"]),
        "min=" + str(stats["min"]),
        "units=" + str(stats["units"]),
        "reps=" + str(stats["reps"]),
    ]
    return " ".join(parts)


def apply_stats(store, tokens):
    n = expect_range(tokens, 1, 2)
    region = None
    if n == 2:
        region = parse_region(tokens[1])
    stats = compute_stats(store, region)
    return [render_stats(stats)]
