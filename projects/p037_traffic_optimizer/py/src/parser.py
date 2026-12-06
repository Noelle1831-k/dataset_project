"""Strict token and integer parsing helpers for the traffic line protocol."""

VALID_MODES = ("fastest", "shortest", "balanced")


def parse_line(line):
    """Return (command, argument tokens), or None for a blank input line."""
    stripped = line.strip()
    if not stripped:
        return None
    parts = stripped.split()
    return parts[0], parts[1:]


def parse_int(token):
    """Parse one optional-sign decimal integer; None means malformed."""
    if token is None or token == "":
        return None
    sign = 1
    start = 0
    if token[0] == "-" or token[0] == "+":
        if token[0] == "-":
            sign = -1
        start = 1
    if start >= len(token):
        return None
    value = 0
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_ints(args):
    """Parse all argument tokens, returning None on the first malformed token."""
    values = []
    for token in args:
        number = parse_int(token)
        if number is None:
            return None
        values.append(number)
    return values


def in_range(value, low, high):
    return value is not None and low <= value <= high


def valid_mode(mode):
    return mode in VALID_MODES


def argument_count(args, expected):
    return len(args) == expected
