"""Token and primitive validation helpers for the ShapeTransformer CLI."""

MAX_INT = 1000000000


def tokenize(line):
    """Split a command line on arbitrary whitespace."""
    return line.split()


def parse_int(text):
    """Parse an optionally signed decimal integer, returning None on failure."""
    if not text:
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    value = int(text)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def valid_id(text):
    """Identifiers contain ASCII letters, digits, or underscore, max length 24."""
    if len(text) == 0 or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def valid_kind(text):
    """Only the three symbolic shape kinds are accepted."""
    return text == "rect" or text == "circle" or text == "tri"


def valid_op(text):
    """Transformation names are a small closed set."""
    return text in ("MOVE", "SCALE", "ROTATE", "SKEW")


def in_range(value, low, high):
    """Inclusive integer range check used by command validators."""
    return value is not None and low <= value <= high
