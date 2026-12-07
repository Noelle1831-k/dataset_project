"""Line tokenisation and validated integer parsing for the dungeon CLI."""

MAX_ID_LEN = 16
MAX_ROOMS = 128
MAX_LINKS = 16
MAX_HISTORY = 128
INT_LIMIT = 1000000000


def tokens(line):
    """Split a raw command line into whitespace separated tokens."""
    return line.split()


def upper(token):
    """Upper-case a command keyword without touching identifiers."""
    return token.upper()


def parse_int(text):
    """Parse an optional-sign decimal integer, returning None when malformed."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body) * sign
    if value > INT_LIMIT or value < -INT_LIMIT:
        return None
    return value


def in_range(text, low, high):
    """Parse an integer and enforce an inclusive bound; None on any failure."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_flag(text):
    """Parse the restricted 0/1 boolean arguments."""
    value = parse_int(text)
    if value is None:
        return None
    if value < 0 or value > 1:
        return None
    return value


def valid_id(text):
    """Accept 1..16 ASCII alphanumeric or underscore characters."""
    if text is None:
        return False
    size = len(text)
    if size < 1 or size > MAX_ID_LEN:
        return False
    for ch in text:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def arity(args, expected):
    """Return True when the token count matches the expected arity."""
    return len(args) == expected
