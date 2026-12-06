"""Strict line tokenizer and scalar validation helpers."""

INT_LIMIT = 1000000000
ID_MAX_LEN = 16


def tokenize(line):
    """Split a raw protocol line on arbitrary whitespace runs."""
    return line.split()


def parse_int(token):
    """Parse an optional-sign decimal literal, or return None when malformed."""
    if not token:
        return None
    sign = 1
    body = token
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if len(body) == 0 or len(body) > 10:
        return None
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        digit = ord(ch) - 48
        total = total * 10 + digit
    total = total * sign
    if total < -INT_LIMIT or total > INT_LIMIT:
        return None
    return total


def parse_range(token, low, high):
    """Parse an integer constrained to the inclusive window [low, high]."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    """Identifiers are 1..16 alphanumeric or underscore characters."""
    if len(token) == 0 or len(token) > ID_MAX_LEN:
        return False
    for ch in token:
        if ch.isalpha() and ch.isascii():
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def arity(tokens, expected):
    """True when the token vector holds exactly the expected argument count."""
    if len(tokens) != expected:
        return False
    return True
