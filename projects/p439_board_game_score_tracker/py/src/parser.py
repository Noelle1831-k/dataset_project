"""Strict token and integer parsing for the score-tracker protocol."""


def tokenize(line):
    """Split one protocol line into whitespace-separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def _all_digits(text):
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, low, high):
    """Parse a strict signed decimal integer inside the inclusive range."""
    if not token:
        return None
    sign = 1
    body = token
    if token[0] == "-" or token[0] == "+":
        if token[0] == "-":
            sign = -1
        body = token[1:]
    if not _all_digits(body):
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def valid_name(token, limit):
    """Accept short ASCII identifier-like names used as stable sort keys."""
    if not token or len(token) > limit:
        return False
    for ch in token:
        if not ch.isascii():
            return False
        if not (ch.isalnum() or ch == "_"):
            return False
    return True
