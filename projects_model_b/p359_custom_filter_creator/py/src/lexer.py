"""Line tokenizer and typed field decoders for the filter CLI."""

MAX_TOKENS = 8
INT_MIN = -100
INT_MAX = 100

ERR_MISSING = "MISSING_ARG"
ERR_DUP = "DUP_KEY"
ERR_BAD_INT = "BAD_INT"
ERR_RANGE = "RANGE"
ERR_BAD_KEY = "BAD_KEY"


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def split_pairs(tokens):
    """Turn `key=value` tokens into an ordered list of pairs."""
    pairs = []
    for token in tokens:
        if token == "":
            continue
        pos = token.find("=")
        if pos <= 0 or pos == len(token) - 1:
            return None, ERR_BAD_KEY
        key = token[:pos].lower()
        value = token[pos + 1:]
        for prev_key, _ in pairs:
            if prev_key == key:
                return None, ERR_DUP
        pairs.append((key, value))
    if len(pairs) > MAX_TOKENS:
        return None, "TOO_MANY_TOKENS"
    return pairs, None


def decode_int(raw):
    """Strict base-10 integer decode; rejects float noise and padding."""
    if raw is None or raw == "":
        return None, ERR_BAD_INT
    sign = 1
    body = raw
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "":
        return None, ERR_BAD_INT
    for ch in body:
        if ch < "0" or ch > "9":
            return None, ERR_BAD_INT
    value = sign * int(body)
    if value < -999999 or value > 999999:
        return None, ERR_BAD_INT
    return value, None


def decode_bounded(raw, low, high):
    """Decode an integer and enforce an inclusive range."""
    value, err = decode_int(raw)
    if err is not None:
        return None, err
    if value < low or value > high:
        return None, ERR_RANGE
    return value, None


def decode_word(raw, allowed):
    """Decode a canonical single-word enum token (case insensitive)."""
    if raw is None or raw == "":
        return None, ERR_BAD_KEY
    upper = raw.upper()
    if upper not in allowed:
        return None, "BAD_VALUE"
    return upper, None
