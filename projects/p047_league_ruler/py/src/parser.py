"""Token and scalar validation shared by the League Ruler command router."""

MAX_INT = 1000000000
ROLES = ("GK", "DEF", "MID", "FWD")
MAX_NAME = 20


def tokenize(line):
    return line.strip().split()


def parse_uint(token, limit=MAX_INT):
    """Return a non-negative integer, or None when the token is not strict digits."""
    if not token or not token.isdigit():
        return None
    if len(token) > 12:
        return None
    value = int(token)
    if value < 0 or value > limit:
        return None
    return value


def valid_name(token):
    if not token or len(token) > MAX_NAME:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def valid_role(token):
    return token in ROLES


def parse_signed(token, limit=MAX_INT):
    """Parse an optional leading minus followed by digits."""
    if not token:
        return None
    negative = token[0] == "-"
    body = token[1:] if negative else token
    if not body or not body.isdigit() or len(body) > 12:
        return None
    value = int(body)
    if value > limit:
        return None
    return -value if negative else value
