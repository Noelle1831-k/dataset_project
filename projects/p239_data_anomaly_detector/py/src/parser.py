"""Line tokenizer and primitive validators shared by every command."""

ID_MIN_LEN = 1
ID_MAX_LEN = 16
VALUE_MIN = -100000
VALUE_MAX = 100000


def tokenize(line):
    """Split a raw input line on arbitrary whitespace."""
    parts = line.split()
    return parts if parts else []


def is_valid_id(token):
    """An id is 1..16 chars drawn from letters, digits, underscore and dash."""
    if not token:
        return False
    if len(token) < ID_MIN_LEN or len(token) > ID_MAX_LEN:
        return False
    for ch in token:
        if ch.isalnum():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(token):
    """Parse a strictly signed decimal integer; returns None on any defect."""
    if not token:
        return None
    body = token
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    return value


def parse_value(token):
    """Parse an integer restricted to the record value range."""
    value = parse_int(token)
    if value is None:
        return None
    if value < VALUE_MIN or value > VALUE_MAX:
        return None
    return value


def parse_bounded(token, low, high):
    """Parse an integer that must fall inside the inclusive [low, high] band."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    """Return the canonical id token or None when the shape is invalid."""
    return token if is_valid_id(token) else None
