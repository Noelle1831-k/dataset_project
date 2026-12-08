"""Line tokenizer, key=value decoder and strict integer/id validators."""

ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
MAX_ID_LEN = 16
KEY_CHARS = "abcdefghijklmnopqrstuvwxyz"


def tokenize(raw):
    """Split one raw input line into whitespace-free tokens."""
    text = raw.strip()
    if text == "":
        return []
    return text.split()


def split_command(tokens):
    """Return (upper-cased command word, argument tokens)."""
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_pairs(tokens, allowed):
    """Decode key=value tokens into a dict, rejecting bad or duplicate keys."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, _, value = token.partition("=")
        key = key.lower()
        if key == "" or value == "":
            return None, "SYNTAX"
        if key not in allowed:
            return None, "BAD_ARG"
        if key in pairs:
            return None, "BAD_ARG"
        pairs[key] = value
    return pairs, None


def decode_int(text, low, high):
    """Strict base-10 decode with an inclusive range check; None on failure."""
    if text is None or text == "":
        return None
    negative = text.startswith("-")
    body = text[1:] if negative else text
    if body == "" or len(body) > 4:
        return None
    for char in body:
        if char not in "0123456789":
            return None
    if len(body) > 1 and body[0] == "0":
        return None
    value = int(body)
    if negative:
        if not body == "0" and low >= 0:
            return None
        value = -value
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    """Accept only bounded ASCII identifiers made of letters, digits, '_'."""
    if text is None or len(text) == 0 or len(text) > MAX_ID_LEN:
        return False
    for char in text:
        if char not in ALNUM:
            return False
    return True
