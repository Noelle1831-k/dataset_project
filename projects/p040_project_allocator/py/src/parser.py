"""Line tokenizer and strict scalar parsing helpers."""

MAX_INT = 2147483647
MIN_INT = -2147483648


def tokenize(line):
    """Split a raw input line on arbitrary whitespace."""
    parts = line.split()
    return parts


def parse_int(text):
    """Parse a strict base-10 signed 32-bit integer; None when malformed."""
    if text is None:
        return None
    body = text
    if body.startswith("-"):
        body = body[1:]
    elif body.startswith("+"):
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    limit = 2147483648 if text.startswith("-") else MAX_INT
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
        if value > limit:
            return None
    if text.startswith("-"):
        return -value
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_non_negative(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def parse_ident(text):
    """Identifiers are lowercase letters, digits and underscores, max 16."""
    if text is None or len(text) == 0 or len(text) > 16:
        return None
    for ch in text:
        low = ch >= "a" and ch <= "z"
        digit = ch >= "0" and ch <= "9"
        if not low and not digit and ch != "_":
            return None
    return text


def parse_priority(text):
    value = parse_int(text)
    if value is None or value < 1 or value > 5:
        return None
    return value


def expect_args(tokens, count, offset):
    """Return True when at least `count` arguments follow `offset`."""
    return len(tokens) >= offset + count
