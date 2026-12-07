"""Deterministic multi-key car rankings."""


def comes_first(left, right):
    if left["best"] != right["best"]:
        return left["best"] > right["best"]
    return left["id"] < right["id"]


def ranked_cars(store):
    result = []
    for car in store.ordered_cars():
        pos = len(result)
        while pos > 0 and comes_first(car, result[pos - 1]):
            pos -= 1
        result.insert(pos, car)
    return result


def top_lines(store, limit=3):
    lines = []
    ranked = ranked_cars(store)
    for index, car in enumerate(ranked):
        if index >= limit:
            break
        lines.append("TOP rank=%d id=%s best=%d runs=%d" % (
            index + 1, car["id"], car["best"], car["runs"]))
    return lines
