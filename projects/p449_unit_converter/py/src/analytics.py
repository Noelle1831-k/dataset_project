"""Aggregate report formatting over registry state and conversion counters."""

from ranking import extremes


def count_units(store):
    total = 0
    for _rec in store.all_units():
        total += 1
    return total


def dim_stats(store):
    groups = {}
    for rec in store.all_units():
        groups[rec["dim"]] = groups.get(rec["dim"], 0) + 1
    return groups


def factor_span(store):
    return extremes(store.all_units())


def format_stats(store, hist):
    units = count_units(store)
    convs = hist.conv_count()
    undone = hist.undone
    dims = store.dim_count()
    low, high = factor_span(store)
    return (
        "OK units=%d convs=%d undone=%d dims=%d minf=%d maxf=%d"
        % (units, convs, undone, dims, low, high)
    )


def format_dim_report(store):
    groups = dim_stats(store)
    keys = sorted(groups.keys())
    parts = ["OK", str(len(keys))]
    for key in keys:
        parts.append("%s:%d" % (key, groups[key]))
    return " ".join(parts)
