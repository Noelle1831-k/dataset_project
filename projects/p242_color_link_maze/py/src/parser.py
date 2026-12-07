"""Line tokenizer and strict integer / range validation helpers."""

MAX_DIM = 20
MIN_DIM = 1
MAX_COLOR = 9
MIN_COLOR = 1
MAX_PATH = 400
MAX_ANCHORS = 64


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Strict integer parse: optional '-' then ASCII digits only."""
    if tok is None:
        return None
    if not tok:
        return None
    start = 0
    sign = 1
    if tok[0] == "-":
        sign = -1
        start = 1
    if start >= len(tok):
        return None
    value = 0
    for i in range(start, len(tok)):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_args(tokens, count):
    """Parse exactly `count` integer arguments, or return None."""
    if len(tokens) != count:
        return None
    out = []
    for tok in tokens:
        value = parse_int(tok)
        if value is None:
            return None
        out.append(value)
    return out


def in_range(value, low, high):
    """Inclusive range guard that tolerates None."""
    if value is None:
        return False
    return value >= low and value <= high


def dim_ok(value):
    return in_range(value, MIN_DIM, MAX_DIM)


def color_ok(value):
    return in_range(value, MIN_COLOR, MAX_COLOR)


def cell_ok(rows, cols, r, c):
    if not in_range(r, 1, rows):
        return False
    if not in_range(c, 1, cols):
        return False
    return True


def parse_path(tokens, need):
    """Parse `need` coordinate pairs from the token tail."""
    if len(tokens) != need:
        return None
    flat = []
    for tok in tokens:
        value = parse_int(tok)
        if value is None:
            return None
        flat.append(value)
    return [(flat[i], flat[i + 1]) for i in range(0, len(flat), 2)]
