"""Line tokenizer and strict primitive decoders for the photo CLI."""

MAX_TOKENS = 8
ID_MAX = 24
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw line into at most MAX_TOKENS whitespace-free tokens."""
    toks = line.split()
    if len(toks) == 0:
        return []
    if len(toks) > MAX_TOKENS:
        return None
    return toks


def parse_int(text):
    """Decode a strict base-10 integer, rejecting empty or non-digit bodies."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    digits = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        digits += 1
    if digits > 9:
        return None
    return sign * int(body)


def parse_id(text):
    """Accept only short alphanumeric identifiers used as photo keys."""
    if text is None or len(text) == 0 or len(text) > ID_MAX:
        return None
    for ch in text:
        if ch not in ID_CHARS:
            return None
    return text


def parse_range(text, low, high):
    """Parse an integer constrained to the inclusive [low, high] window."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value
