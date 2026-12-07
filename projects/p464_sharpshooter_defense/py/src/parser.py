"""Line tokenizer and strict argument parsers for the defense engine."""

MAX_UNITS = 8
MAX_ENEMIES = 256
MAX_HISTORY = 32
MAX_LEVEL = 5

RIFLES = [
    {"name": "MK1", "power": 2, "range": 6, "acc": 7500, "cost": 40},
    {"name": "MK2", "power": 3, "range": 9, "acc": 8000, "cost": 90},
    {"name": "M24", "power": 5, "range": 12, "acc": 8500, "cost": 160},
]


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    parts = []
    buf = ""
    for ch in line:
        if ch == " " or ch == "\t":
            if buf != "":
                parts.append(buf)
                buf = ""
        else:
            buf += ch
    if buf != "":
        parts.append(buf)
    return parts


def parse_int(text):
    """Parse a bounded signed integer, returning None when malformed."""
    if text is None or text == "":
        return None
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        body = text[1:]
    else:
        sign = 1
        body = text
    if body == "" or len(body) > 12:
        return None
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > 100000000:
            return None
    return sign * total


def parse_pos(text):
    """Parse a `x,y` coordinate pair into a tuple, or None."""
    if text is None:
        return None
    comma = -1
    for i, ch in enumerate(text):
        if ch == ",":
            if comma >= 0:
                return None
            comma = i
    if comma < 0:
        return None
    x = parse_int(text[:comma])
    y = parse_int(text[comma + 1:])
    if x is None or y is None:
        return None
    return (x, y)


def valid_id(text):
    """Unit identifiers are short and composed only of word characters."""
    if text is None or len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if ch >= "a" and ch <= "z":
            continue
        if ch >= "A" and ch <= "Z":
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def find_rifle(name):
    """Return the rifle entry index by name, or -1 when unknown."""
    if name is None:
        return -1
    for i in range(len(RIFLES)):
        if RIFLES[i]["name"] == name:
            return i
    return -1


def in_bounds(state, x, y):
    """Check a tile against the active grid."""
    if state is None or not state.inited:
        return False
    return 0 <= x < state.w and 0 <= y < state.h
