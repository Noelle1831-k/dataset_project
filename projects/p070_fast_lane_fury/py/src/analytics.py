"""Aggregate statistics over the result ledger."""


def collect_times(state):
    times = []
    for res in state["results"]:
        times.append(res["ms"])
    return times


def median_of(ordered):
    n = len(ordered)
    if n == 0:
        return None
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def stats(state):
    times = collect_times(state)
    out = {"cars": len(state["cars"]), "races": len(times)}
    if not times:
        out["best"] = None
        out["worst"] = None
        out["mean"] = None
        out["median"] = None
        return out
    ordered = sorted(times)
    total = 0
    for value in ordered:
        total += value
    out["best"] = ordered[0]
    out["worst"] = ordered[-1]
    out["mean"] = total // len(ordered)
    out["median"] = median_of(ordered)
    return out


def format_stats(out):
    def slot(key):
        value = out[key]
        if value is None:
            return "-"
        return str(value)

    return "STATS cars={} races={} best={} worst={} mean={} median={}".format(
        out["cars"], out["races"], slot("best"), slot("worst"),
        slot("mean"), slot("median"))
