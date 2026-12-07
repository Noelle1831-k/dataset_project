"""Filtering, range scans and predicate matching over the fleet."""

import parser


def query_entity(w, tokens):
    """QUERY <id> prints the full record of one entity."""
    if len(tokens) != 2:
        return ["ERR ARGS"]
    eid = tokens[1]
    if not parser.valid_id(eid):
        return ["ERR SYNTAX"]
    ent = w.find(eid)
    if ent is None:
        return ["ERR NOTFOUND"]
    line = "ENTITY %s %s %d %d %d %d %d" % (
        ent.eid,
        ent.kind,
        ent.x,
        ent.y,
        ent.hp,
        ent.score,
        ent.active,
    )
    return [line]


def sort_ids(rows):
    """Stable lexicographic identifier ordering."""
    out = list(rows)
    n = len(out)
    for i in range(1, n):
        key = out[i]
        j = i - 1
        while j >= 0 and out[j].eid > key.eid:
            out[j + 1] = out[j]
            j -= 1
        out[j + 1] = key
    return out


def query_kind(w, tokens):
    """QUERY kind <kind> lists active entities of one kind, id-ascending."""
    if len(tokens) != 3:
        return ["ERR ARGS"]
    kind = tokens[2]
    if not parser.valid_kind(kind):
        return ["ERR ARGS"]
    rows = []
    for ent in w.entities:
        if ent.active and ent.kind == kind:
            rows.append(ent)
    rows = sort_ids(rows)
    if not rows:
        return ["LIST %s 0" % kind]
    lines = ["LIST %s %d" % (kind, len(rows))]
    for ent in rows:
        lines.append("ROW %s %d %d %d %d" % (ent.eid, ent.x, ent.y, ent.hp, ent.score))
    return lines


def in_box(ent, x0, y0, x1, y1):
    """Inclusive bounding-box membership test."""
    if ent.x < x0 or ent.x > x1:
        return False
    if ent.y < y0 or ent.y > y1:
        return False
    return True


def query_range(w, tokens):
    """QUERY range <x0> <y0> <x1> <y1> over active entities."""
    if len(tokens) != 6:
        return ["ERR ARGS"]
    x0, ok0 = parser.parse_int_arg(tokens, 2, 0, 98)
    y0, ok1 = parser.parse_int_arg(tokens, 3, 0, 98)
    x1, ok2 = parser.parse_int_arg(tokens, 4, 0, 98)
    y1, ok3 = parser.parse_int_arg(tokens, 5, 0, 98)
    if not (ok0 and ok1 and ok2 and ok3):
        return ["ERR RANGE"]
    if x0 > x1 or y0 > y1:
        return ["ERR ARGS"]
    rows = []
    for ent in w.entities:
        if not ent.active:
            continue
        if in_box(ent, x0, y0, x1, y1):
            rows.append(ent)
    rows = sort_ids(rows)
    lines = ["BOX %d %d %d %d %d" % (x0, y0, x1, y1, len(rows))]
    for ent in rows:
        lines.append("ROW %s %s %d %d %d" % (ent.eid, ent.kind, ent.x, ent.y, ent.hp))
    return lines


def dispatch_query(w, tokens):
    """Route QUERY variants; always returns a list of output lines."""
    if len(tokens) < 2:
        return ["ERR ARGS"]
    sub = tokens[1]
    if sub == "kind":
        return query_kind(w, tokens)
    if sub == "range":
        return query_range(w, tokens)
    if sub == "all":
        if len(tokens) != 2:
            return ["ERR ARGS"]
        rows = sort_ids([ent for ent in w.entities if ent.active])
        lines = ["ALL %d" % len(rows)]
        for ent in rows:
            lines.append("ROW %s %s %d %d" % (ent.eid, ent.kind, ent.hp, ent.score))
        return lines
    return query_entity(w, tokens)
