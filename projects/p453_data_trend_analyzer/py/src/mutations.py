"""State transitions for the series store."""

from store import MAX_SERIES, MAX_POINTS


def create_series(store, ident, name, values):
    if store.find(ident) is not None:
        return "DUPLICATE"
    if len(store.items) >= MAX_SERIES:
        return "LIMIT"
    store.create(ident, name, values)
    return None


def set_value(store, ident, pos, value):
    series = store.find(ident)
    if series is None:
        return "NOT_FOUND", None
    if pos < 0 or pos > series.length():
        return "RANGE", None
    if pos == series.length() and series.length() >= MAX_POINTS:
        return "LIMIT", None
    old_len = series.length()
    if pos == old_len:
        old_value = 0
        series.values.append(value)
    else:
        old_value = series.values[pos]
        series.values[pos] = value
    return None, {"pos": pos, "old_value": old_value, "old_len": old_len}


def delete_series(store, ident):
    series = store.find(ident)
    if series is None:
        return "NOT_FOUND", None
    return None, store.detach(ident)
