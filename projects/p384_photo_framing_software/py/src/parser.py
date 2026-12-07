"""Line tokenizer and strict integer / token validators."""

STYLES = ("artistic", "classic", "modern")
EFFECTS = ("glow", "none", "shadow", "vignette")
SORTS = ("area", "border", "id", "x", "y")
KINDS = ("FRAME", "MOVE", "RESIZE", "EFFECT", "DELETE")


def tokenize(line):
    """Split a raw stdin line into trimmed tokens."""
    return line.split()


def parse_int(text):
    """Return (value, True) for a strict signed decimal, else (0, False)."""
    if text is None or len(text) == 0:
        return (0, False)
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0:
        return (0, False)
    i = 0
    while i < len(body):
        if body[i] < "0" or body[i] > "9":
            return (0, False)
        i += 1
    value = int(text)
    if value < -1000000000 or value > 1000000000:
        return (0, False)
    return (value, True)


def parse_uint(text):
    value, ok = parse_int(text)
    if not ok or value < 0:
        return (0, False)
    return (value, True)


def in_range(value, low, high):
    return value >= low and value <= high


def is_name(text, limit):
    """Lowercase ascii letter token of length 1..limit."""
    if text is None or len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        if ch < "a" or ch > "z":
            return False
    return True


def in_set(text, allowed):
    for item in allowed:
        if item == text:
            return True
    return False


def arity(tokens, expected):
    return len(tokens) == expected


def int_args(tokens, start, count):
    """Parse count integers starting at index start; return (values, ok)."""
    values = []
    i = start
    while i < start + count:
        if i >= len(tokens):
            return ([], False)
        value, ok = parse_int(tokens[i])
        if not ok:
            return ([], False)
        values.append(value)
        i += 1
    return (values, True)
