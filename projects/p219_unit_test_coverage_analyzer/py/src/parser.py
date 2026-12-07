"""Line tokenizer and primitive validation helpers."""

MAX_ID_LEN = 24
MAX_LINES = 100000
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def split_line(line):
    """Split a raw protocol line into stripped, non-empty tokens."""
    return line.split()


def parse_int(tok):
    """Parse an optional sign integer; return None when malformed."""
    if not tok:
        return None
    start = 0
    if tok[0] == "-":
        start = 1
    elif tok[0] == "+":
        start = 1
    if start >= len(tok):
        return None
    value = 0
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    if tok[0] == "-":
        value = -value
    return value


def valid_id(tok):
    """Identifiers are short, non-empty and restricted to ASCII word chars."""
    if tok is None or len(tok) == 0 or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if ch not in ID_CHARS:
            return False
    return True


def in_line_bounds(value, total):
    """A line number must be positive and inside the file."""
    if value is None:
        return False
    return value >= 1 and value <= total


def parse_test_args(args):
    """Validate token syntax of `[tid, fid, a, b]`; bounds are checked later."""
    if len(args) != 4:
        return None
    if not valid_id(args[0]) or not valid_id(args[1]):
        return None
    lo = parse_int(args[2])
    hi = parse_int(args[3])
    if lo is None or hi is None:
        return None
    return (args[0], args[1], lo, hi)
