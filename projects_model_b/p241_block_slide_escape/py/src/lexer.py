"""Line tokenizer and strict scalar decoders."""

INT_MIN = -2147483647
INT_MAX = 2147483647


def tokenize_line(line):
    """Split a command line on whitespace, returning an empty list for blanks."""
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(text, lo=INT_MIN, hi=INT_MAX):
    """Decode a strict base-10 integer in [lo, hi], or return None."""
    if text is None or text == "":
        return None
    pos = 0
    if text[0] == "-" or text[0] == "+":
        pos = 1
    if pos == len(text):
        return None
    while pos < len(text):
        if not ("0" <= text[pos] <= "9"):
            return None
        pos += 1
    value = int(text, 10)
    if value < lo or value > hi:
        return None
    return value


def parse_pair(text, lo=INT_MIN, hi=INT_MAX):
    """Decode a comma-separated coordinate pair."""
    if text is None:
        return None
    parts = text.split(",")
    if len(parts) != 2:
        return None
    first = parse_int(parts[0], lo, hi)
    second = parse_int(parts[1], lo, hi)
    if first is None or second is None:
        return None
    return (first, second)


def parse_kv(tokens, allowed, required=()):
    """Decode key=value tokens, rejecting duplicates, unknown and missing keys."""
    result = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key not in allowed:
            return None
        if key in result:
            return None
        result[key] = value
    for key in required:
        if key not in result:
            return None
    return result


def decode_int_map(params, keys, lo, hi):
    """Decode the named integer fields or return None on any bad value."""
    decoded = {}
    for key in keys:
        value = parse_int(params.get(key), lo, hi)
        if value is None:
            return None
        decoded[key] = value
    return decoded


def require_arity(tokens, count):
    """Return the tail tokens when the exact arity matches, otherwise None."""
    if len(tokens) != count:
        return None
    return tokens
