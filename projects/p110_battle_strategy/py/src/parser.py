"""Line tokenizer and primitive validation helpers for the battle engine."""

MAX_INT_TEXT = 12
INT_LIMIT = 1000000
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    if text is None or len(text) == 0 or len(text) > MAX_INT_TEXT:
        return None
    start = 0
    if text[0] == "-":
        if len(text) == 1:
            return None
        start = 1
    i = start
    while i < len(text):
        ch = text[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    value = int(text)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_non_negative(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def valid_name(text):
    if text is None or len(text) == 0 or len(text) > 31:
        return False
    for ch in text:
        if ch not in NAME_CHARS:
            return False
    return True


def upper_token(text):
    return text.upper()
