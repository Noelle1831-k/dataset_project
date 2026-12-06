"""Strict line tokenizer and scalar parsers shared by the traffic engine."""

ID_CHARS = frozenset(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
)


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    """Parse an optional-sign base-10 integer, returning None on junk."""
    if text is None or text == "":
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "" or len(body) > 12:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def parse_bounded(text, low, high):
    """Parse an integer constrained to the inclusive range [low, high]."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    """A segment/node identifier is 1..16 chars from [A-Za-z0-9_]."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > 16:
        return False
    return all(ch in ID_CHARS for ch in text)


def check_arity(tokens, expected):
    """Return True when the token count matches the command arity."""
    if len(tokens) != expected:
        return False
    return True
