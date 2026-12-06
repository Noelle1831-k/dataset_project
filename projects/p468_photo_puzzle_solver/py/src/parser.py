"""Line tokenizer and strict integer/identifier validation helpers."""

_ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
_INT_LIMIT = 2000000000


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def to_int(token):
    """Parse an optionally signed decimal integer without exceptions."""
    if token is None or token == "":
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in token[start:]:
        digit = ord(ch) - ord("0")
        value = value * 10 + digit
        if value > _INT_LIMIT:
            return None
    if token[0] == "-":
        value = -value
    return value


def in_range(value, low, high):
    """Return true only for a parsed integer inside the inclusive range."""
    return value is not None and low <= value <= high


def valid_id(token):
    """Identifiers are short non-empty alphanumeric/underscore tokens."""
    if token is None or len(token) == 0 or len(token) > 20:
        return False
    for ch in token:
        if ch not in _ID_CHARS:
            return False
    return True


def valid_category(token):
    """Category labels reuse identifier syntax but have a tighter length cap."""
    if not valid_id(token):
        return False
    return len(token) <= 16


def require_count(tokens, expected):
    """Exact argument-count guard used by the command router."""
    return len(tokens) == expected
