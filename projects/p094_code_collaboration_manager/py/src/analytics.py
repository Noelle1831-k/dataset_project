"""Aggregate statistics with pure integer mean, median and churn math."""

from parser import expect


def median_value(values):
    if not values:
        return 0
    values.sort()
    count = len(values)
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def busiest_dev(store):
    best = None
    for dev in sorted(store.devs.values(), key=lambda d: d.did):
        if best is None or dev.commits > best.commits:
            best = dev
    return best.did if best is not None else "-"


def handle_stats(store, tokens):
    if not expect(tokens, 1):
        return "ERR SYNTAX"
    sizes = [item.lines for item in store.files.values()]
    total = 0
    for value in sizes:
        total += value
    mean = total // len(sizes) if sizes else 0
    changed = store.total_changed()
    churn = (changed * 10000) // total if total > 0 else 0
    return "STATS devs={} files={} commits={} lines={} mean={} median={} churn={} top={}".format(
        len(store.devs),
        len(sizes),
        store.total_commits,
        total,
        mean,
        median_value(sizes),
        churn,
        busiest_dev(store),
    )
