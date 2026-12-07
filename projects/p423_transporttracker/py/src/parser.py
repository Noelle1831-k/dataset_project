"""Strict token and integer parsing helpers for the transport protocol."""

MAX_INT = 1000000000


def tokenize(line):
    """Split a protocol line into whitespace-delimited fields."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token, upper=MAX_INT):
    """Parse a non-negative decimal integer, returning None on any defect."""
    if token is None or token == "":
        return None
    if len(token) > 10:
        return None
    for char in token:
        if char < "0" or char > "9":
            return None
    value = 0
    for char in token:
        value = value * 10 + (ord(char) - ord("0"))
        if value > upper:
            return None
    return value


def valid_id(token):
    """IDs are short ASCII tokens safe for byte-order sorting."""
    if token is None:
        return False
    size = len(token)
    if size < 1 or size > 16:
        return False
    for char in token:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            return False
    return True


def valid_line(token):
    if token is None or len(token) < 1 or len(token) > 8:
        return False
    for char in token:
        if not (char.isascii() and char.isalnum()):
            return False
    return True


def valid_mode(token, allow_any=False):
    if allow_any and token == "*":
        return True
    return token == "bus" or token == "train" or token == "taxi"


def valid_range(value, low, high):
    return value is not None and value >= low and value <= high
