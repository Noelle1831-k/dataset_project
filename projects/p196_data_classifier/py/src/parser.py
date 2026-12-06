"""Token and integer validation helpers for the classifier protocol."""

MAX_FEATURES = 8
MAX_CLASSES = 8
MAX_ID_LEN = 32
MAX_FEATURE_VALUE = 10000


def valid_id(text):
    """Identifiers are compact ASCII tokens used as map keys."""
    if text is None:
        return False
    length = len(text)
    if length == 0 or length > MAX_ID_LEN:
        return False
    for ch in text:
        if ch.isalpha() or ch.isdigit() or ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(text):
    """Strict signed decimal parser; malformed input returns None."""
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start == len(text):
        return None
    for idx in range(start, len(text)):
        if text[idx] < "0" or text[idx] > "9":
            return None
    value = int(text)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def parse_count(text, low, high):
    """Parse a bounded count and return None when outside the domain."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_feature(text):
    """Feature values use a narrower range than command counters."""
    value = parse_int(text)
    if value is None:
        return None
    if value < -MAX_FEATURE_VALUE or value > MAX_FEATURE_VALUE:
        return None
    return value


def split_command(line):
    """Whitespace tokenization with an early empty-line guard."""
    tokens = line.split()
    if len(tokens) == 0:
        return []
    return tokens
