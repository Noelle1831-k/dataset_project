"""Token decoding and strict lexical validation for command lines."""

MAX_INT = 1_000_000


def tokenize(line):
    """Split a command line into whitespace-delimited tokens."""
    return line.strip().split()


def split_pair(token):
    """Decode one key=value token, returning (key, value) or (None, None)."""
    if token.count("=") != 1:
        return None, None
    key, value = token.split("=", 1)
    if not key or not value:
        return None, None
    return key.lower(), value


def decode_int(raw):
    """Decode a strict signed decimal integer without reflection or locale tricks."""
    if not raw:
        return None
    digits = raw[1:] if raw[0] in "+-" else raw
    if not digits or any(ch < "0" or ch > "9" for ch in digits):
        return None
    if len(digits) > 15:
        return None
    return int(raw)


def decode_bounded(raw, low=0, high=MAX_INT):
    """Decode an integer and enforce inclusive bounds."""
    value = decode_int(raw)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(raw):
    """Check the stable module identifier shape."""
    if not raw or len(raw) > 16:
        return False
    first = raw[0]
    if not (first.isalnum() and first.isascii()):
        return False
    for ch in raw[1:]:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def parse_pairs(tokens):
    """Parse tokens after the verb into a dictionary, rejecting duplicates."""
    pairs = {}
    for token in tokens:
        key, value = split_pair(token)
        if key is None or key in pairs:
            return None
        pairs[key] = value
    return pairs
