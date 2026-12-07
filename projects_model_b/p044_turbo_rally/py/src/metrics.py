"""Integer statistical rollups and canonical report formatting."""


def summarize(values):
    """Compute best, floor mean, lower median, p90, spread and outliers."""
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return {"n": 0, "best": 0, "mean": 0, "median": 0,
                "p90": 0, "spread": 0, "outliers": 0}
    best = ordered[0]
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    middle = count // 2
    if count % 2:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    p90_index = (count * 90 + 99) // 100 - 1
    if p90_index < 0:
        p90_index = 0
    p90 = ordered[p90_index]
    spread = ordered[-1] - best
    if median > best:
        cutoff = median + 2 * (median - best)
    else:
        cutoff = median
    outliers = sum(1 for value in ordered if value > cutoff)
    return {"n": count, "best": best, "mean": mean, "median": median,
            "p90": p90, "spread": spread, "outliers": outliers}


def report_lines(car, registry):
    """Render a stable two-line vehicle report."""
    attempts = registry.attempt_count(car.id)
    finishes = registry.status_count(car.id, "finished")
    dnfs = registry.status_count(car.id, "dnf")
    values = [row.time_ms for row in registry.results
              if row.id == car.id and row.status == "finished"]
    stats = summarize(values)
    head = ("REPORT id=%s name=%s class=%s grip=%d power=%d mass=%d "
            "durability=%d tunes=%d" % (car.id, car.name, car.klass, car.grip,
                                        car.power, car.mass, car.durability,
                                        car.tunes))
    tail = ("STATS id=%s attempts=%d finishes=%d dnfs=%d best_ms=%d mean_ms=%d "
            "median_ms=%d p90_ms=%d spread_ms=%d outliers=%d"
            % (car.id, attempts, finishes, dnfs, stats["best"], stats["mean"],
               stats["median"], stats["p90"], stats["spread"],
               stats["outliers"]))
    return [head, tail]
