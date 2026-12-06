"""Strict token and integer parsing helpers for the coach line protocol."""

MAX_TOKEN = 24


def split_line(line):
    """Split a raw stdin line into trimmed non-empty tokens."""
    tokens = []
    for token in line.strip().split():
        trimmed = token.strip()
        if trimmed:
            tokens.append(trimmed)
    return tokens


def is_digit_text(text):
    """Return True when text is a pure ASCII decimal literal."""
    if not text:
        return False
    start = 0
    if text[0] in "+-":
        start = 1
    if start >= len(text):
        return False
    for index in range(start, len(text)):
        ch = text[index]
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, low, high):
    """Parse a bounded integer, returning None on any syntax/range failure."""
    if token is None or len(token) > MAX_TOKEN or not is_digit_text(token):
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_pid(token):
    """Validate a player id of the exact shape P<digits>."""
    if token is None or len(token) < 2 or len(token) > MAX_TOKEN:
        return None
    if token[0] != "P":
        return None
    body = token[1:]
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    if len(body) > 1 and body[0] == "0":
        return None
    return token


def upper_token(token):
    """Uppercase a command or action token without touching the payload."""
    if token is None:
        return ""
    return token.upper()


def arity(tokens, expected):
    """Check the token count of a command line."""
    return len(tokens) == expected
