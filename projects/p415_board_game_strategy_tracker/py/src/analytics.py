from store import MAX_PLAYS


def trunc_div(num, den):
    """Division truncating toward zero, identical in every runtime."""
    if den == 0:
        return 0
    if num < 0:
        return -((-num) // den)
    return num // den


def median_of(sorted_points):
    n = len(sorted_points)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return sorted_points[mid]
    return trunc_div(sorted_points[mid - 1] + sorted_points[mid], 2)


def grade_of(eval_score, count):
    if count == 0:
        return "N"
    if eval_score >= 500:
        return "S"
    if eval_score >= 300:
        return "A"
    if eval_score >= 100:
        return "B"
    if eval_score >= 0:
        return "C"
    return "D"


def aggregate(store):
    count = store.count()
    total = 0
    risk_total = 0
    low = 0
    high = 0
    points = []
    first = True
    for play in store.plays:
        value = play["points"]
        points.append(value)
        total += value
        risk_total += play["risk"]
        if first:
            low = value
            high = value
            first = False
            continue
        if value < low:
            low = value
        if value > high:
            high = value
    points.sort()
    mean = trunc_div(total, count) if count > 0 else 0
    eval_score = total * 5 - risk_total * 2 + count * 10
    return {
        "count": count,
        "sum": total,
        "mean": mean,
        "median": median_of(points),
        "min": low,
        "max": high,
        "risk": risk_total,
        "eval": eval_score,
        "grade": grade_of(eval_score, count),
    }


def do_stats(store):
    agg = aggregate(store)
    head = ("ST " + str(agg["count"]) + " " + str(agg["sum"]) + " "
            + str(agg["mean"]) + " " + str(agg["median"]) + " "
            + str(agg["min"]) + " " + str(agg["max"]) + " "
            + str(agg["risk"]) + " " + str(agg["eval"]) + " "
            + agg["grade"])
    config = ("CFG " + store.name + " " + str(store.target) + " "
              + str(store.max_turns) + " " + str(store.turn_seq) + " "
              + str(MAX_PLAYS - store.count()))
    return [head, config]
