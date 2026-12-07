"""State transitions: create, move, resize and delete with validation."""

from parser import in_range, validate_box
from store import Tile

BORDER_MAX = 64
TONE_MAX = 255
Z_MAX = 999


def check_domain(w, h, border, tone, z):
    """Return the first domain violation code, or OK."""
    if w < 1 or h < 1:
        return "RANGE"
    if not in_range(border, 0, BORDER_MAX):
        return "RANGE"
    if not in_range(tone, 0, TONE_MAX):
        return "RANGE"
    if not in_range(z, 0, Z_MAX):
        return "RANGE"
    return "OK"


def do_create(state, args):
    """CREATE id x y w h z border tone -> 'OK <id>' or error code."""
    tid = args[0]
    x, y, w, h, z, border, tone = args[1:]
    code = check_domain(w, h, border, tone, z)
    if code != "OK":
        return code
    code = validate_box(x, y, w, h, state.cw, state.ch)
    if code != "OK":
        return code
    if state.has(tid):
        return "DUP"
    tile = Tile(tid, x, y, w, h, z, border, tone)
    state.add_tile(tile)
    return "OK"


def do_move(state, args):
    """MOVE id x y -> 'OK' or error code."""
    tid, x, y = args[0], args[1], args[2]
    tile = state.get(tid)
    if tile is None:
        return "ID"
    code = validate_box(x, y, tile.w, tile.h, state.cw, state.ch)
    if code != "OK":
        return code
    tile.x = x
    tile.y = y
    return "OK"


def do_resize(state, args):
    """RESIZE id w h border -> 'OK' or error code."""
    tid, w, h, border = args[0], args[1], args[2], args[3]
    if w < 1 or h < 1:
        return "RANGE"
    if not in_range(border, 0, BORDER_MAX):
        return "RANGE"
    tile = state.get(tid)
    if tile is None:
        return "ID"
    code = validate_box(tile.x, tile.y, w, h, state.cw, state.ch)
    if code != "OK":
        return code
    tile.w = w
    tile.h = h
    tile.border = border
    return "OK"


def do_delete(state, args):
    """DELETE id -> 'OK' or error code."""
    tid = args[0]
    if not state.has(tid):
        return "ID"
    state.drop_tile(tid)
    return "OK"


def do_canvas(state, args):
    """CANVAS w h -> 'OK' or error code."""
    w, h = args[0], args[1]
    if not in_range(w, 1, 20000) or not in_range(h, 1, 20000):
        return "RANGE"
    if state.count() > 0:
        return "STATE"
    state.cw = w
    state.ch = h
    return "OK"


def snapshot(state, tid):
    """Copy of the tile with the given id, or None when absent."""
    tile = state.get(tid)
    if tile is None:
        return None
    return tile.clone()
