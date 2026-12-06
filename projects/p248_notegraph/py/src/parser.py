"""Tokenizing and field validation for the NoteGraph line protocol."""

COLORS = ("red", "blue", "green", "amber", "violet")
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split a protocol line on runs of blanks, dropping the trailing newline."""
    cleaned = line.strip("\r\n")
    tokens = cleaned.split()
    return tokens


def parse_int(text):
    """Parse a plain optional-sign decimal integer; None when malformed."""
    if text is None or len(text) == 0:
        return None
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0 or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    sign = -1 if text[0] == "-" else 1
    return sign * int(body)


def field_ok(text, low, high):
    """True when text is a name-like token whose length lies in [low, high]."""
    if text is None:
        return False
    n = len(text)
    if n < low or n > high:
        return False
    return all(c in NAME_CHARS for c in text)


def valid_id(text):
    return field_ok(text, 1, 16)


def valid_title(text):
    return field_ok(text, 1, 24)


def valid_label(text):
    return field_ok(text, 1, 16)


def valid_color(text):
    return text in COLORS


def clamp_int(text, low, high):
    """Parse and range-check one integer argument; None when out of range."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value
