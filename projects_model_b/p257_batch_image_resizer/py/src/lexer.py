"""Tokenizer and primitive decoders shared by the resizer service modules."""

FORMATS = ("JPEG", "PNG", "GIF")
MODES = ("FIT", "CROP", "STRETCH")
COMMANDS = ("REGISTER", "RESIZE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT")


def tokenize(line):
    """Split a raw input line and normalize the command word."""
    parts = line.strip().split()
    if not parts:
        return []
    parts[0] = parts[0].upper()
    return parts


def decode_int(text, low, high):
    """Decode an optionally signed decimal integer inside inclusive bounds."""
    if not text:
        return None
    body = text
    sign = 1
    if body[0] in "+-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    """Accept short ASCII identifiers made of letters, digits, dash and underscore."""
    if not text or len(text) > 24:
        return False
    for ch in text:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or (ch in "0123456789_-")
        if not ok:
            return False
    return True


def decode_enum(text, choices):
    """Normalize and validate a canonical enum token."""
    if text is None:
        return None
    value = text.upper()
    return value if value in choices else None
