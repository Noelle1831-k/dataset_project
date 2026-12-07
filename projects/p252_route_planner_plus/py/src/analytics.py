"""Aggregate statistics over score-ordered route selections."""

from ranking import compute_score


def statistics(store, mode):
    values = []
    total = 0
    for rid in store.ids():
        route = store.get(rid)
        if mode == "*" or route["mode"] == mode:
            score = compute_score(route)
            values.append(score)
            total += score
    count = len(values)
    if count == 0:
        return {"count": 0, "sum": 0, "mean": 0,
                "median": 0, "min": 0, "max": 0}
    values.sort()
    mean = total // count
    median = values[(count - 1) // 2]
    return {"count": count, "sum": total, "mean": mean,
            "median": median, "min": values[0], "max": values[-1]}


def stats_line(store, mode):
    result = statistics(store, mode)
    fields = [str(result["count"]), str(result["sum"]), str(result["mean"]),
              str(result["median"]), str(result["min"]), str(result["max"])]
    return "STATS " + " ".join(fields)
