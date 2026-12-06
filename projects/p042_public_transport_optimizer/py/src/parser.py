"""Tokenizer and strict integer/id validation primitives."""

ID_MAX = 16
MAX_MINUTES = 100000
MAX_FARE = 100000
MAX_DIST = 100000
MAX_HOPS = 12
MAX_STOPS = 128
MAX_ROUTES = 512
MAX_HISTORY = 512


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.split()


def is_comment(tokens):
    return len(tokens) > 0 and tokens[0].startswith("#")


def parse_int(token):
    """Return a non-negative int, or None when the token is not plain digits."""
    if token is None or len(token) == 0 or len(token) > 9:
        return None
    value = 0
    for ch in token:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return value


def int_in_range(value, low, high):
    return value is not None and low <= value <= high


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > ID_MAX:
        return False
    for ch in token:
        inside = ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"
        if not inside:
            return False
    return True


