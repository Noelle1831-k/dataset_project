"""Token and scalar validation helpers for the build estimator protocol."""

ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
FIELD_NAMES = ("modules", "loc", "complexity", "team")


def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_nonneg(text):
    """Return a non-negative integer, or None when the token is not valid."""
    if not text or not text.isdigit():
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    return value


def parse_positive(text):
    """Return a positive integer, or None when the token is not valid."""
    value = parse_nonneg(text)
    if value is None or value <= 0:
        return None
    return value


def valid_id(token):
    """Check identifier length and character set without exceptions."""
    if not token or len(token) > 32:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def field_index(name):
    """Map a writable field name to its stable index, or -1 if unknown."""
    index = 0
    while index < len(FIELD_NAMES):
        if FIELD_NAMES[index] == name:
            return index
        index += 1
    return -1


def in_range(value, low, high):
    """Inclusive integer range predicate used by all record mutations."""
    return value is not None and value >= low and value <= high


def field_bounds(index):
    """Return the inclusive lower and upper bounds for a field index."""
    if index == 0:
        return 0, 10000
    if index == 1:
        return 0, 100000000
    if index == 2:
        return 1, 100
    if index == 3:
        return 1, 256
    return -1, -1
