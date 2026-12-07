"""Tokenizing and primitive validation helpers for the SportsStats CLI."""

MAX_IDENT_LEN = 16
INT_MIN = -1000000000
INT_MAX = 1000000000


def split_fields(line):
    """Split a raw input line into whitespace separated fields."""
    return line.strip().split()


def parse_int(token, lo, hi):
    """Strict integer parse with an inclusive range check; None when invalid."""
    if token is None or len(token) == 0:
        return None
    body = token[1:] if token[0] == "-" else token
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < lo or value > hi:
        return None
    return value


def parse_bounded(token):
    """Parse a metric value inside the global integer window."""
    return parse_int(token, INT_MIN, INT_MAX)


def valid_ident(token):
    """Accept short ASCII identifiers made of letters, digits, '_' or '-'."""
    if token is None or len(token) == 0 or len(token) > MAX_IDENT_LEN:
        return False
    for ch in token:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True
