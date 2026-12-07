"""Line tokenizer and strict integer/argument validation helpers."""

ERR_BAD_CMD = "BAD_CMD"
ERR_ARGS = "ARGS"
ERR_NO_INIT = "NO_INIT"
ERR_BOUNDS = "BOUNDS"
ERR_RANGE = "RANGE"

_ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def tokenize(line):
    line = line.strip()
    if not line:
        return []
    return line.split()


def is_int(tok):
    if not tok:
        return False
    i = 0
    if tok[0] == "-" or tok[0] == "+":
        i = 1
        if len(tok) == 1:
            return False
    while i < len(tok):
        if tok[i] < "0" or tok[i] > "9":
            return False
        i += 1
    return True


def parse_int(tok):
    if not is_int(tok):
        return None
    return int(tok)


def parse_uint(tok):
    """Parse a non-negative integer; negative input yields None."""
    if not tok or tok[0] == "-":
        return None
    val = parse_int(tok)
    if val is None or val < 0:
        return None
    return val


def parse_side(tok):
    if tok == "*":
        return -1
    val = parse_uint(tok)
    if val is None or val > 1:
        return None
    return val


def parse_kind(tok):
    if tok == "*":
        return -1
    val = parse_uint(tok)
    if val is None or val > 2:
        return None
    return val


def valid_id(tok):
    if not tok:
        return False
    if len(tok) > 16:
        return False
    for ch in tok:
        if ch not in _ID_CHARS:
            return False
    return True


def in_bounds(val, lo, hi):
    return val >= lo and val <= hi


def clamp(val, lo, hi):
    if val < lo:
        return lo
    if val > hi:
        return hi
    return val


def chebyshev(x0, y0, x1, y1):
    dx = abs(x0 - x1)
    dy = abs(y0 - y1)
    return dx if dx > dy else dy


def check_arity(tokens, expected):
    if len(tokens) != expected + 1:
        return False
    return True
