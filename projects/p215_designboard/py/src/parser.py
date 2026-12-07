"""Tokenizing and validation helpers for the DesignBoard CLI."""

KINDS = ("SHAPE", "IMAGE", "ICON", "NOTE")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse a strictly signed base-10 integer; return None on failure."""
    if tok is None or len(tok) == 0:
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        value = int(tok, 10)
    except ValueError:
        return None
    return value


def parse_uint(tok, lo, hi):
    """Parse an integer constrained to the inclusive range [lo, hi]."""
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def is_ident(tok):
    """Identifiers are 1..16 lowercase letters, digits or underscores."""
    if tok is None or len(tok) == 0 or len(tok) > 16:
        return False
    for ch in tok:
        if ch >= "a" and ch <= "z":
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_kind(tok):
    """Return the canonical kind string or None when not recognised."""
    if tok is None:
        return None
    upper = tok.upper()
    if upper in KINDS:
        return upper
    return None


def arity(args, count):
    """True when the argument vector length equals the expected count."""
    return len(args) == count


def area_of(elem):
    """Non-negative rectangle area."""
    return elem["w"] * elem["h"]


def squared_distance(ax, ay, aw, ah, bx, by, bw, bh):
    """Squared distance between the integer centres of two rectangles."""
    dx = (bx * 2 + bw) - (ax * 2 + aw)
    dy = (by * 2 + bh) - (ay * 2 + ah)
    return (dx * dx + dy * dy) // 4


def inside_box(elem, bx, by, bw, bh):
    """Element must be fully contained in the query box."""
    if elem["x"] < bx or elem["y"] < by:
        return False
    if elem["x"] + elem["w"] > bx + bw:
        return False
    if elem["y"] + elem["h"] > by + bh:
        return False
    return True


def contains_rect(x, y, w, h, px, py, pw, ph):
    """Rectangle containment test reusing inside_box semantics."""
    return inside_box({"x": px, "y": py, "w": pw, "h": ph}, x, y, w, h)
