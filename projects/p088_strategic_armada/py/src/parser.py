"""Line tokenizer and primitive argument parsers for the armada engine."""

MAX_TOKEN_LEN = 64
MAX_INT_DIGITS = 9
SECTOR_MIN = 0
SECTOR_MAX = 9


def tokenize(line):
    """Split a raw input line into whitespace separated fields."""
    fields = []
    for raw in line.split():
        if len(raw) > MAX_TOKEN_LEN:
            return None
        fields.append(raw)
    return fields


def is_valid_id(text):
    """A ship id is 1..8 alphanumeric characters."""
    if not text or len(text) > 8:
        return False
    for ch in text:
        if ch.isalpha() or ch.isdigit():
            continue
        return False
    return True


def parse_int(text):
    """Parse an optional-sign decimal integer, returning None on failure."""
    if not text or len(text) > MAX_INT_DIGITS:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_bounded(text, low, high):
    """Parse an integer constrained to the inclusive range [low, high]."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_sector(text):
    """Parse a sector selector; '*' means every sector and maps to -1."""
    if text == "*":
        return -1
    return parse_bounded(text, SECTOR_MIN, SECTOR_MAX)


def parse_class(text):
    """Normalise and validate a ship class token."""
    if not text:
        return None
    upper = text.upper()
    if len(upper) > 8:
        return None
    return upper
