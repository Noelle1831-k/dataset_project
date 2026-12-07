"""Filtering, range scans and listing projection for the unit registry."""

from ranking import sort_units


def select_units(store, dim):
    if dim is None:
        records = store.all_units()
    else:
        records = store.dim_units(dim)
    return sort_units(records)


def format_unit(rec):
    return "%s:%s:%d:%d" % (rec["name"], rec["dim"], rec["factor"], rec["offset"])


def list_units(store, dim):
    records = select_units(store, dim)
    parts = ["OK", str(len(records))]
    for rec in records:
        parts.append(format_unit(rec))
    return " ".join(parts)


def scan_factor(store, dim, low, high):
    hits = []
    for rec in select_units(store, dim):
        if rec["factor"] >= low and rec["factor"] <= high:
            hits.append(rec)
    return hits


def count_matches(store, dim, low, high):
    total = 0
    for rec in select_units(store, dim):
        if rec["factor"] < low:
            continue
        if rec["factor"] > high:
            continue
        total += 1
    return total
