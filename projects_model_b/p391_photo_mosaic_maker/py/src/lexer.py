"""Line tokenizing, canonical integer decoding and argument validation."""
from domain import MODE_CODES, MAX_SIDE, MAX_STOCK, valid_grid

IDENT_MAX = 16
INT_MAX_DIGITS = 9
FILTER_MAX_TOP = 50
ROLLBACK_MAX = 1000


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_ident(tok):
    """Identifiers are 1..16 ASCII chars of [A-Za-z0-9_-]."""
    if not tok or len(tok) > IDENT_MAX:
        return False
    for ch in tok:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z")
                or ("0" <= ch <= "9") or ch == "_" or ch == "-"):
            return False
    return True


def decode_uint(tok):
    """Decode a canonical unsigned decimal token, or None."""
    if not tok or len(tok) > INT_MAX_DIGITS:
        return None
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def decode_bounded(tok, low, high):
    """Decode an integer constrained to an inclusive range."""
    val = decode_uint(tok)
    if val is None or val < low or val > high:
        return None
    return val


def decode_colour(tok):
    return decode_bounded(tok, 0, 255)


def decode_mode(tok):
    """Map a mode tag to its integer code, or None."""
    return MODE_CODES.get(tok)


def decode_tile_args(args):
    """Validate `<r> <g> <b> <stock>` after the tile id."""
    if len(args) != 4:
        return None
    r = decode_colour(args[0])
    g = decode_colour(args[1])
    b = decode_colour(args[2])
    stock = decode_bounded(args[3], 0, MAX_STOCK)
    if r is None or g is None or b is None or stock is None:
        return None
    return (r, g, b, stock)


def decode_grid_args(args):
    """Validate `<cols> <rows>` and the canonical cell capacity."""
    if len(args) != 2:
        return None
    cols = decode_bounded(args[0], 1, MAX_SIDE)
    rows = decode_bounded(args[1], 1, MAX_SIDE)
    if cols is None or rows is None or not valid_grid(cols, rows):
        return None
    return (cols, rows)


def decode_window(args):
    """Validate FILTER bounds; return (bounds, top, error_code)."""
    if len(args) not in (6, 7):
        return (None, 0, "ARG")
    bounds = []
    for idx in range(6):
        val = decode_colour(args[idx])
        if val is None:
            return (None, 0, "ARG")
        bounds.append(val)
    if (bounds[0] > bounds[3] or bounds[1] > bounds[4]
            or bounds[2] > bounds[5]):
        return (None, 0, "RANGE")
    top = 5
    if len(args) == 7:
        top = decode_bounded(args[6], 1, FILTER_MAX_TOP)
        if top is None:
            return (None, 0, "ARG")
    return (bounds, top, None)


def decode_rollback(args):
    """Validate `<mid> <k>` for the rollback command."""
    if len(args) != 2:
        return None
    k = decode_bounded(args[1], 1, ROLLBACK_MAX)
    if k is None:
        return None
    return k
