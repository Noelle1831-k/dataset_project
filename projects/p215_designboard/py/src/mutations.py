"""State transitions: create, move, restyle, link and delete."""

import parser
import store


def cmd_canvas(canvas, args):
    """Initialize the canvas dimensions."""
    if not parser.arity(args, 2):
        return "ERR BAD_ARG"
    width = parser.parse_uint(args[0], 1, 5000)
    height = parser.parse_uint(args[1], 1, 5000)
    if width is None or height is None:
        return "ERR BAD_ARG"
    canvas.reset(width, height)
    return "OK CANVAS %d %d" % (width, height)


def cmd_add(canvas, args):
    """Create one element inside the canvas bounds."""
    if not canvas.ready():
        return "ERR NO_CANVAS"
    if not parser.arity(args, 6):
        return "ERR BAD_ARG"
    ident = args[0]
    if not parser.is_ident(ident):
        return "ERR BAD_ARG"
    kind = parser.parse_kind(args[1])
    if kind is None:
        return "ERR BAD_KIND"
    x = parser.parse_uint(args[2], 0, 5000)
    y = parser.parse_uint(args[3], 0, 5000)
    w = parser.parse_uint(args[4], 1, 5000)
    h = parser.parse_uint(args[5], 1, 5000)
    if x is None or y is None or w is None or h is None:
        return "ERR BAD_ARG"
    if canvas.has(ident):
        return "ERR DUP_ID"
    if x + w > canvas.width or y + h > canvas.height:
        return "ERR OUT_OF_BOUNDS"
    layer = canvas.next_layer
    elem = store.build_element(ident, kind, x, y, w, h, layer)
    canvas.insert(elem)
    return "OK ADD %s %d" % (ident, layer)


def cmd_move(canvas, args):
    """Translate an element by an integer delta, rejecting escapes."""
    if not canvas.ready():
        return "ERR NO_CANVAS"
    if not parser.arity(args, 3):
        return "ERR BAD_ARG"
    ident = args[0]
    dx = parser.parse_int(args[1])
    dy = parser.parse_int(args[2])
    if dx is None or dy is None:
        return "ERR BAD_ARG"
    elem = canvas.get(ident)
    if elem is None:
        return "ERR NO_ID"
    nx = elem["x"] + dx
    ny = elem["y"] + dy
    if nx < 0 or ny < 0:
        return "ERR OUT_OF_BOUNDS"
    if nx + elem["w"] > canvas.width or ny + elem["h"] > canvas.height:
        return "ERR OUT_OF_BOUNDS"
    elem["x"] = nx
    elem["y"] = ny
    return "OK MOVE %s %d %d" % (ident, nx, ny)


def cmd_style(canvas, args):
    """Assign a discrete style token in the inclusive range 0..9."""
    if not canvas.ready():
        return "ERR NO_CANVAS"
    if not parser.arity(args, 2):
        return "ERR BAD_ARG"
    ident = args[0]
    value = parser.parse_uint(args[1], 0, 9)
    if value is None:
        return "ERR BAD_ARG"
    elem = canvas.get(ident)
    if elem is None:
        return "ERR NO_ID"
    elem["style"] = value
    return "OK STYLE %s %d" % (ident, value)


def cmd_link(canvas, args):
    """Insert a directed connector between two distinct elements."""
    if not canvas.ready():
        return "ERR NO_CANVAS"
    if not parser.arity(args, 2):
        return "ERR BAD_ARG"
    src = args[0]
    dst = args[1]
    if not canvas.has(src) or not canvas.has(dst):
        return "ERR NO_ID"
    if src == dst:
        return "ERR SELF_LINK"
    if canvas.has_link(src, dst):
        return "ERR DUP_LINK"
    canvas.add_link(src, dst)
    return "OK LINK %s %s %d" % (src, dst, canvas.link_count)


def cmd_del(canvas, args):
    """Delete an element and every connector touching it."""
    if not canvas.ready():
        return "ERR NO_CANVAS"
    if not parser.arity(args, 1):
        return "ERR BAD_ARG"
    ident = args[0]
    if not canvas.has(ident):
        return "ERR NO_ID"
    dropped = canvas.remove(ident)
    return "OK DEL %s %d" % (ident, dropped)
