"""Deterministic multi-key ranking with explicit tie-breaking."""

import parser
import query


def rank_key(canvas, ident):
    """Composite ordering key: area descending, style descending, id ascending."""
    elem = canvas.elements[ident]
    return (-parser.area_of(elem), -elem["style"], ident)


def rank_all(canvas):
    """All identifiers in canonical ranking order."""
    ids = list(canvas.elements.keys())
    ids.sort(key=lambda ident: rank_key(canvas, ident))
    return ids


def cmd_rank(canvas, args):
    """Emit the top-k slice of the ranked board."""
    if not canvas.ready():
        return ["ERR NO_CANVAS"]
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    k = parser.parse_uint(args[0], 0, 100)
    if k is None:
        return ["ERR BAD_ARG"]
    ordered = rank_all(canvas)
    emit = k
    if len(ordered) < emit:
        emit = len(ordered)
    lines = ["OK RANK %d" % emit]
    index = 0
    while index < emit:
        ident = ordered[index]
        elem = canvas.elements[ident]
        lines.append("%s %d %d" % (ident, parser.area_of(elem), elem["style"]))
        index += 1
    return lines


def top_area(canvas, limit):
    """Highest-area identifiers, used by analytics range reports."""
    if limit <= 0:
        return []
    ordered = rank_all(canvas)
    slice_ids = ordered[:limit]
    return slice_ids


def best_style(canvas):
    """Return the identifier with the greatest style then least area."""
    ids = list(canvas.elements.keys())
    if len(ids) == 0:
        return None
    ids.sort(key=lambda ident: (-canvas.elements[ident]["style"],
                                parser.area_of(canvas.elements[ident]), ident))
    return ids[0]


def stable_pair_order(canvas, ids):
    """Sort by identifier using query ordering for stability checks."""
    return query.sort_by_position(canvas, ids)
