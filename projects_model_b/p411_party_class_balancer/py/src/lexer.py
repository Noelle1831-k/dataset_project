"""Token decoding and bounds validation for the line protocol."""

ID_CHARS = frozenset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
DIGITS = frozenset("0123456789")


def split_line(raw):
    """Split a raw input line into whitespace-separated tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def valid_id(token):
    """Return True for a portable 1..12 character class identifier."""
    if len(token) < 1 or len(token) > 12:
        return False
    for char in token:
        if char not in ID_CHARS:
            return False
    return True


def decode_int(token, low, high):
    """Decode one ASCII decimal integer inside inclusive bounds."""
    if not token:
        return None
    body = token
    negative = False
    if token[0] == "-":
        negative = True
        body = token[1:]
    elif token[0] == "+":
        return None
    if not body or len(body) > 10:
        return None
    for char in body:
        if char not in DIGITS:
            return None
    value = int(body)
    if negative:
        value = -value
    if value < low or value > high:
        return None
    return value


def command_of(tokens):
    """Return the normalized command token, or an empty string."""
    if not tokens:
        return ""
    return tokens[0].upper()


def token_count(tokens, expected):
    """Check an exact token count including the command itself."""
    return len(tokens) == expected
