"""State transitions for canvas creation, tiles, placement and erasure."""

from parser import clip_interval, parse_identifier, parse_integer, parse_scaled_span, parse_style
from store import MAX_SIDE, Tile
from history import push_snapshot


def apply_style(color, style):
    """Map a source color through the canvas effect without floating point."""
    if style == 1:
        return 255 - color
    if style == 2:
        return color // 2
    return color


def command_canvas(state, args):
    """Create a fresh canvas, optionally selecting an effect style."""
    if len(args) not in (2, 3):
        return ["ERR SYNTAX"]
    width, error = parse_integer(args[0], 1, MAX_SIDE)
    if error is not None:
        return ["ERR " + error]
    height, error = parse_integer(args[1], 1, MAX_SIDE)
    if error is not None:
        return ["ERR " + error]
    style = 0
    if len(args) == 3:
        style, error = parse_style(args[2])
        if error is not None:
            return ["ERR " + error]
    state.reset(width, height, style)
    return ["OK CANVAS %d %d %d" % (width, height, style)]


def command_tile(state, args):
    """Register a tile or update an existing definition in place."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if len(args) != 5:
        return ["ERR SYNTAX"]
    tid = parse_identifier(args[0])
    if tid is None:
        return ["ERR BAD_ID"]
    color, error = parse_integer(args[1], 0, 255)
    if error is not None:
        return ["ERR " + error]
    width, error = parse_integer(args[2], 1, 32)
    if error is not None:
        return ["ERR " + error]
    height, error = parse_integer(args[3], 1, 32)
    if error is not None:
        return ["ERR " + error]
    focus, error = parse_integer(args[4], 0, 100)
    if error is not None:
        return ["ERR " + error]
    canvas = state.canvas
    tile = canvas.tile_index.get(tid)
    if tile is None:
        tile = Tile(tid, color, width, height, focus)
        canvas.tiles.append(tile)
        canvas.tile_index[tid] = tile
        status = "CREATED"
    else:
        tile.color = color
        tile.width = width
        tile.height = height
        tile.focus = focus
        status = "UPDATED"
    return ["OK TILE %s %s" % (tid, status)]


def command_place(state, args):
    """Stamp a clipped, scaled tile footprint over the canvas."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if len(args) != 4:
        return ["ERR SYNTAX"]
    tid = parse_identifier(args[0])
    if tid is None:
        return ["ERR BAD_ID"]
    canvas = state.canvas
    tile = canvas.tile_index.get(tid)
    if tile is None:
        return ["ERR UNKNOWN_TILE"]
    x, error = parse_integer(args[1], -500, 500)
    if error is not None:
        return ["ERR " + error]
    y, error = parse_integer(args[2], -500, 500)
    if error is not None:
        return ["ERR " + error]
    scale, error = parse_integer(args[3], 25, 400)
    if error is not None:
        return ["ERR " + error]
    span_x = parse_scaled_span(tile.width, scale)
    span_y = parse_scaled_span(tile.height, scale)
    clip_x = clip_interval(x, span_x, canvas.width)
    clip_y = clip_interval(y, span_y, canvas.height)
    if clip_x is None or clip_y is None:
        return ["ERR OUT_OF_CANVAS"]
    push_snapshot(canvas)
    owner = canvas.tiles.index(tile) + 1
    color = apply_style(tile.color, canvas.style)
    x1, x2 = clip_x
    y1, y2 = clip_y
    for row in range(y1, y2 + 1):
        for col in range(x1, x2 + 1):
            canvas.colors[row][col] = color
            canvas.owners[row][col] = owner
    area = (x2 - x1 + 1) * (y2 - y1 + 1)
    return ["OK PLACE %s %d %d %d %d %d" % (tid, area, x1, y1, x2, y2)]


def command_erase(state, args):
    """Clear an in-bounds inclusive rectangle and record only real changes."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if len(args) != 4:
        return ["ERR SYNTAX"]
    values = []
    for token in args:
        value, error = parse_integer(token, 0, MAX_SIDE - 1)
        if error is not None:
            return ["ERR " + error]
        values.append(value)
    x1, y1, x2, y2 = values
    if x1 > x2 or y1 > y2:
        return ["ERR BAD_RECT"]
    canvas = state.canvas
    if x2 >= canvas.width or y2 >= canvas.height:
        return ["ERR OUT_OF_CANVAS"]
    changed = 0
    for row in range(y1, y2 + 1):
        for col in range(x1, x2 + 1):
            if canvas.owners[row][col] != 0 or canvas.colors[row][col] != 0:
                changed += 1
    if changed > 0:
        push_snapshot(canvas)
        for row in range(y1, y2 + 1):
            for col in range(x1, x2 + 1):
                canvas.colors[row][col] = 0
                canvas.owners[row][col] = 0
    return ["OK ERASE %d" % changed]
