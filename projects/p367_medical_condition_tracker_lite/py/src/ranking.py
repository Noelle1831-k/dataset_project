"""Deterministic multi-key ranking with stable tie-breaks."""

from parser import parse_int, parse_filter


def _sort_key(cond):
    # Descending severity, descending duration, ascending id.
    return (-cond.severity, -cond.duration, cond.id)


def _rank_key(cond):
    return (cond.severity * 1000000 + cond.duration * 10 + 9)


def rank_conditions(store, history, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return ("ERR", ["ERR ARGS"])
    k = parse_int(tokens[1], 1, 1000)
    if k is None:
        return ("ERR", ["ERR RANGE"])
    mode = "ALL"
    if len(tokens) == 3:
        mode = parse_filter(tokens[2])
        if mode is None:
            return ("ERR", ["ERR FILTER"])
    rows = store.selected(mode)
    rows.sort(key=_sort_key)
    lines = []
    emitted = 0
    for cond in rows:
        if emitted >= k:
            break
        emitted += 1
        lines.append(" ".join([
            str(emitted),
            str(cond.id),
            cond.name,
            str(cond.severity),
            str(cond.duration),
        ]))
    lines.append("COUNT " + str(emitted))
    return ("OK", lines)


def best_condition(rows):
    """Select the single top condition, or None for an empty set."""
    best = None
    for cond in rows:
        if best is None:
            best = cond
            continue
        if _sort_key(cond) < _sort_key(best):
            best = cond
    return best
