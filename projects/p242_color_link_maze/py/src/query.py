"""Read-only queries: cell lookup, colour scan, anchor list and board dump."""

from parser import cell_ok, color_ok, parse_int


def _pairs(cells):
    out = ""
    for r, c in cells:
        out += " %d,%d" % (r, c)
    return out


def handle_query(store, tokens):
    """Return (status, lines) for one QUERY invocation."""
    if len(tokens) < 2:
        return ("ERR", ["ERR ARGS"])
    sub = tokens[1]
    if sub == "BOARD":
        if len(tokens) != 2:
            return ("ERR", ["ERR ARGS"])
        lines = ["BOARD %d %d" % (store.rows, store.cols)]
        for r in range(1, store.rows + 1):
            row = ""
            for c in range(1, store.cols + 1):
                value = store.get(r, c)
                if value == 0:
                    row += "."
                else:
                    row += str(value)
            lines.append(row)
        return ("OK", lines)
    if sub == "CELL":
        if len(tokens) != 4:
            return ("ERR", ["ERR ARGS"])
        r = parse_int(tokens[2])
        c = parse_int(tokens[3])
        if r is None or c is None:
            return ("ERR", ["ERR ARGS"])
        if not cell_ok(store.rows, store.cols, r, c):
            return ("ERR", ["ERR RANGE"])
        value = store.get(r, c)
        mark = "." if value == 0 else str(value)
        return ("OK", ["CELL %d %d %s" % (r, c, mark)])
    if sub == "COLOR" or sub == "ANCHORS":
        if len(tokens) != 3:
            return ("ERR", ["ERR ARGS"])
        color = parse_int(tokens[2])
        if color is None:
            return ("ERR", ["ERR ARGS"])
        if not color_ok(color):
            return ("ERR", ["ERR COLOR"])
        if sub == "COLOR":
            cells = store.color_cells(color)
            line = "COLOR %d %d%s" % (color, len(cells), _pairs(cells))
            return ("OK", [line])
        cells = store.anchors_of(color)
        line = "ANCHORS %d %d%s" % (color, len(cells), _pairs(cells))
        return ("OK", [line])
    return ("ERR", ["ERR ARGS"])
