"""Aggregate statistics and report line formatting."""


def summarize(store):
    active = store.size()
    total = 0
    biggest = 0
    fixed = 0
    prio_sum = 0
    for tid in store.order:
        task = store.get(tid)
        if task is None:
            continue
        total += task.dur
        if task.dur > biggest:
            biggest = task.dur
        if task.fixed == 1:
            fixed += 1
        prio_sum += task.prio
    mean = 0
    if active > 0:
        mean = total // active
    return {
        "active": active,
        "total": total,
        "mean": mean,
        "max": biggest,
        "fixed": fixed,
        "prio_sum": prio_sum,
    }


def stats_line(store):
    data = summarize(store)
    return "STATS %d %d %d %d %d %d" % (
        data["active"], data["total"], data["mean"],
        data["max"], data["fixed"], data["prio_sum"],
    )


def hist_line(store, hist):
    return "HIST %d %d" % (hist.depth(), store.applied)


def load_ratio(store):
    data = summarize(store)
    lines = [stats_line(store)]
    used = 0
    if store.work > 0:
        used = (data["total"] * 10000) // store.work
    lines.append("LOAD %d" % used)
    return lines


def render_stats(store, mode):
    if mode == "LOAD":
        return load_ratio(store)
    return [stats_line(store)]
