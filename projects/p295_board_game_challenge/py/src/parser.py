"""Line tokenizer and strict integer argument parsing helpers."""

MIN_DIM = 2
MAX_ROWS = 20
MAX_COLS = 20
MIN_VALUE = 1
MAX_VALUE = 99
MAX_DIGITS = 9


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Parse an optionally signed decimal integer, returning None on garbage."""
    if not text:
        return None
    negative = False
    if text[0] == "-":
        negative = True
        body = text[1:]
    elif text[0] == "+":
        body = text[1:]
    else:
        body = text
    if not body:
        return None
    if len(body) > MAX_DIGITS:
        return None
    digits = 0
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        digits += 1
    if digits == 0:
        return None
    return -value if negative else value


def parse_args(tokens, expected):
    """Parse `expected` integer arguments from a token list."""
    if len(tokens) != expected:
        return None
    out = []
    for item in tokens:
        value = parse_int(item)
        if value is None:
            return None
        out.append(value)
    return out


def verb_of(tokens):
    """Return the upper-cased command verb of the first token."""
    if not tokens:
        return ""
    return tokens[0].upper()


def in_board(rows, cols, r, c):
    """Bounds predicate for a nonzero board."""
    if rows <= 0 or cols <= 0:
        return False
    if r < 0 or c < 0:
        return False
    if r >= rows or c >= cols:
        return False
    return True


def clamp(value, low, high):
    """Clamp an integer into the inclusive [low, high] window."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def valid_dimension(value, maximum=MAX_ROWS):
    return value >= MIN_DIM and value <= maximum


def valid_value(value):
    return value >= MIN_VALUE and value <= MAX_VALUE
