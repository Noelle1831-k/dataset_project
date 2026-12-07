"""Token decoding and lexical validation for the line protocol."""

ID_MAX = 16
LABEL_MAX = 16
COORD_MIN = -100000
COORD_MAX = 100000


def tokenize(line):
    """Split a physical line into whitespace-delimited tokens."""
    return line.strip().split()


LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
DIGITS = "0123456789"
WORD = LETTERS + DIGITS + "_"


def is_identifier(text):
    """Return True when text is a valid 1..16 character identifier."""
    if len(text) < 1 or len(text) > ID_MAX:
        return False
    for ch in text:
        if ch not in WORD:
            return False
    return True


def is_label(text):
    """Return True for a class label beginning with an ASCII letter."""
    if len(text) < 1 or len(text) > LABEL_MAX or text[0] not in LETTERS:
        return False
    for ch in text:
        if ch not in WORD:
            return False
    return True


def decode_int(token, low, high):
    """Decode a plain decimal integer, returning (value, error_code)."""
    if not token:
        return 0, "TYPE"
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return 0, "TYPE"
    try:
        value = int(token)
    except ValueError:
        return 0, "TYPE"
    if value < low or value > high:
        return 0, "RANGE"
    return value, None


def decode_coord(token):
    """Decode one bounded coordinate token."""
    return decode_int(token, COORD_MIN, COORD_MAX)
