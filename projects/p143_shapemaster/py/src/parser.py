"""Tokenizing and primitive argument validation for ShapeMaster."""

SHAPE_TYPES = ("rect", "circle", "tri", "poly")
MIN_COORD = -100000
MAX_COORD = 100000
MIN_SIZE = 1
MAX_SIZE = 10000
MAX_COLOR = 15
MAX_ID = 1000000
INT_CAP = 1000000000


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse a signed decimal integer without raising; None means invalid."""
    if tok is None or tok == "":
        return None
    idx = 0
    sign = 1
    if tok[0] == "+" or tok[0] == "-":
        sign = -1 if tok[0] == "-" else 1
        idx = 1
    if idx >= len(tok):
        return None
    value = 0
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_CAP:
            return None
        idx += 1
    return sign * value


def valid_id(value):
    return value is not None and 1 <= value <= MAX_ID


def valid_group(value):
    return value is not None and 1 <= value <= MAX_ID


def valid_coord(value):
    return value is not None and MIN_COORD <= value <= MAX_COORD


def valid_size(value):
    return value is not None and MIN_SIZE <= value <= MAX_SIZE


def valid_color(value):
    return value is not None and 0 <= value <= MAX_COLOR


def valid_type(tok):
    return tok in SHAPE_TYPES


def parse_axis(tok):
    if tok == "x" or tok == "y":
        return tok
    return None


def parse_args(tokens, count):
    """Convert exactly `count` tokens into ints, or None on any failure."""
    if len(tokens) != count:
        return None
    values = []
    for tok in tokens:
        parsed = parse_int(tok)
        if parsed is None:
            return None
        values.append(parsed)
    return values


def check_shape_args(args):
    """Validate the seven numeric fields of ADD; return an error code or None."""
    sid, x, y, w, h, color = args
    if not valid_id(sid):
        return "RANGE"
    if not valid_coord(x) or not valid_coord(y):
        return "RANGE"
    if not valid_size(w) or not valid_size(h):
        return "RANGE"
    if not valid_color(color):
        return "RANGE"
    return None
