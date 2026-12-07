"""Token decoding and strict scalar validation for the Warlords CLI."""
TERRAINS = ("PLAINS", "FOREST", "HILLS", "DESERT", "COAST")
MAX_ID = 9999
MAX_NAME = 12
MAX_GOLD = 99999
MAX_TROOPS = 1000


def tokenize(line):
    """Split a raw stdin line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(token):
    """Return a signed decimal integer, or None for malformed text."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return None
    try:
        return int(token)
    except ValueError:
        return None


def in_range(value, low, high):
    return value is not None and low <= value <= high


def valid_name(token):
    """Names are short, non-empty ASCII identifiers."""
    if len(token) < 1 or len(token) > MAX_NAME:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_terrain(token):
    if token in TERRAINS:
        return token
    return None


def parse_id(token):
    value = parse_int(token)
    if not in_range(value, 1, MAX_ID):
        return None
    return value


def parse_nonnegative(token, high):
    value = parse_int(token)
    if not in_range(value, 0, high):
        return None
    return value
