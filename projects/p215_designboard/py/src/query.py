"""Filtering, range scans and predicate matching over the board."""

import parser


def sort_by_position(canvas, ids):
    """Order identifiers by ascending y, then x, then identifier."""
    result = list(ids)

    def key(ident):
        elem = canvas.get(ident)
        return (elem["y"], elem["x"], ident)

    result.sort(key=key)
    return result


def query_id(canvas, args):
    """Emit the full record for a single element."""
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    ident = args[0]
    elem = canvas.get(ident)
    if elem is None:
        return ["ERR NO_ID"]
    line = "OK QUERY %s %s %d %d %d %d %d %d %d %d" % (
        elem["id"], elem["kind"], elem["x"], elem["y"], elem["w"], elem["h"],
        elem["style"], elem["layer"], canvas.out_degree(ident),
        canvas.in_degree(ident),
    )
    return [line]


def query_box(canvas, args):
    """List elements fully contained in the axis-aligned selection box."""
    if len(args) != 4:
        return ["ERR BAD_ARG"]
    bx = parser.parse_uint(args[0], 0, 5000)
    by = parser.parse_uint(args[1], 0, 5000)
    bw = parser.parse_uint(args[2], 0, 5000)
    bh = parser.parse_uint(args[3], 0, 5000)
    if bx is None or by is None or bw is None or bh is None:
        return ["ERR BAD_ARG"]
    hits = []
    for ident in canvas.elements:
        if parser.inside_box(canvas.elements[ident], bx, by, bw, bh):
            hits.append(ident)
    ordered = sort_by_position(canvas, hits)
    lines = ["OK QUERY %d" % len(ordered)]
    for ident in ordered:
        elem = canvas.elements[ident]
        lines.append("%s %d %d" % (ident, elem["x"], elem["y"]))
    return lines


def query_layer(canvas, args):
    """List all elements pinned at one layer index."""
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    layer = parser.parse_uint(args[0], 0, 100000)
    if layer is None:
        return ["ERR BAD_ARG"]
    hits = []
    for ident in canvas.elements:
        if canvas.elements[ident]["layer"] == layer:
            hits.append(ident)
    ordered = sorted(hits)
    lines = ["OK QUERY %d" % len(ordered)]
    for ident in ordered:
        lines.append(ident)
    return lines


def query_kind(canvas, args):
    """List elements of a kind ordered by area descending then id."""
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    kind = parser.parse_kind(args[0])
    if kind is None:
        return ["ERR BAD_KIND"]
    hits = []
    for ident in canvas.elements:
        if canvas.elements[ident]["kind"] == kind:
            hits.append(ident)

    def key(ident):
        elem = canvas.elements[ident]
        return (-parser.area_of(elem), ident)

    ordered = sorted(hits, key=key)
    lines = ["OK QUERY %d" % len(ordered)]
    for ident in ordered:
        elem = canvas.elements[ident]
        lines.append("%s %d" % (ident, parser.area_of(elem)))
    return lines


def query_near(canvas, args):
    """Nearest element centres by squared distance, capped at five rows."""
    if len(args) != 2:
        return ["ERR BAD_ARG"]
    px = parser.parse_uint(args[0], 0, 5000)
    py = parser.parse_uint(args[1], 0, 5000)
    if px is None or py is None:
        return ["ERR BAD_ARG"]
    rows = []
    for ident in canvas.elements:
        elem = canvas.elements[ident]
        dist = parser.squared_distance(px, py, 0, 0, elem["x"], elem["y"],
                                       elem["w"], elem["h"])
        rows.append((dist, ident))
    rows.sort(key=lambda pair: (pair[0], pair[1]))
    cap = 5
    if len(rows) < cap:
        cap = len(rows)
    lines = ["OK QUERY %d" % cap]
    index = 0
    while index < cap:
        lines.append("%s %d" % (rows[index][1], rows[index][0]))
        index += 1
    return lines


def dispatch(canvas, args):
    """Route the QUERY sub-mode to the matching collector."""
    if len(args) == 0:
        return ["ERR BAD_MODE"]
    mode = args[0].upper()
    rest = args[1:]
    if mode == "ID":
        return query_id(canvas, rest)
    if mode == "BOX":
        return query_box(canvas, rest)
    if mode == "LAYER":
        return query_layer(canvas, rest)
    if mode == "KIND":
        return query_kind(canvas, rest)
    if mode == "NEAR":
        return query_near(canvas, rest)
    return ["ERR BAD_MODE"]
