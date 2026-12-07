"""Tokenizing and validation helpers for the kingdom protocol."""

NAME_MAX = 16
TYPES = ("castle", "farm", "market", "mine", "barracks")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def _isdigits(text):
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_positive(token):
    """Parse a plain non-negative decimal integer, or None."""
    if not token or not _isdigits(token):
        return None
    value = int(token)
    if value > 1000000000:
        return None
    return value


def is_name(token):
    """Building names are lowercase alphanumerics plus underscore."""
    if not token or len(token) > NAME_MAX:
        return False
    for ch in token:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def is_type(token):
    return token in TYPES


def type_index(token):
    """Canonical ordinal of a building type, -1 when unknown."""
    index = 0
    while index < len(TYPES):
        if TYPES[index] == token:
            return index
        index += 1
    return -1


def clamp_nonneg(value):
    return value if value > 0 else 0
