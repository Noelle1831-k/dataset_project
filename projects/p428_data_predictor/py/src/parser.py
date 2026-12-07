"""Strict token and integer parsing for the predictor protocol."""

ID_MIN = 1
ID_MAX = 1000000000
VALUE_MIN = -100000
VALUE_MAX = 100000


def tokenize(line):
    """Split one protocol line on arbitrary whitespace."""
    return line.split()


def is_integer_token(text):
    """Return True only for an optional sign followed by decimal digits."""
    if not text:
        return False
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start == len(text):
        return False
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text, low, high):
    """Parse a bounded base-10 integer, returning None on any violation."""
    if not is_integer_token(text):
        return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    """Parse a record identifier."""
    return parse_int(text, ID_MIN, ID_MAX)


def parse_value(text):
    """Parse one feature or target value."""
    return parse_int(text, VALUE_MIN, VALUE_MAX)


def parse_k(text):
    """Parse the neighbor count used by PREDICT."""
    return parse_int(text, 1, 1000)
