"""Tokenization and defensive scalar decoding for the sales protocol."""
MAX_ID = 16
MAX_REP = 12
MAX_REGION = 8
MAX_AMOUNT = 1000000000
MAX_TARGET = 1000000000
ID_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")


def tokenize(line):
    """Split a physical line on whitespace after rejecting control characters."""
    stripped = line.strip()
    if any(ord(char) < 32 for char in stripped):
        return None
    return [piece for piece in stripped.split() if piece]


def parse_int(text, low, high):
    """Decode an unsigned decimal integer inside an inclusive range."""
    if text is None or not text.isdigit() or len(text) > 10:
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def parse_ident(text, limit=MAX_ID):
    """Normalize a safe identifier, returning None on bad characters."""
    if text is None or len(text) < 1 or len(text) > limit:
        return None
    if not all(char in ID_CHARS for char in text):
        return None
    return text.upper()


def parse_status(text):
    """Decode one of the three filter statuses."""
    value = None if text is None else text.upper()
    if value not in ("OPEN", "CLOSED", "ANY"):
        return None
    return value


def parse_kv(tokens, allowed):
    """Decode key=value options with duplicate and unknown-key rejection."""
    options = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if key not in allowed or key in options or not value:
            return None
        options[key] = value
    return options
