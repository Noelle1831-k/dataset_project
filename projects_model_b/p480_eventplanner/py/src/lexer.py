"""Line lexer: token splitting and strict typed token decoders."""

MAX_ID_LEN = 15
MAX_NUM_LEN = 9


def split_tokens(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return [tok for tok in line.strip().split() if tok]


def parse_key_values(tokens):
    """Decode trailing key=value tokens; return (mapping, error)."""
    values = {}
    for tok in tokens:
        if "=" not in tok:
            return {}, "ERR ARG"
        key, _, raw = tok.partition("=")
        if not key or not raw or key in values:
            return {}, "ERR ARG"
        values[key] = raw
    return values, None


def check_keys(values, required, optional=()):
    """Enforce required keys and reject any key outside the allowed set."""
    allowed = set(required) | set(optional)
    for key in values:
        if key not in allowed:
            return "ERR ARG"
    for key in required:
        if key not in values:
            return "ERR ARG"
    return None


def decode_int(text, low, high):
    """Decode an unsigned decimal literal inside [low, high]."""
    if not text or len(text) > MAX_NUM_LEN:
        return 0, "ERR TYPE"
    if not text.isascii() or not text.isdigit():
        return 0, "ERR TYPE"
    value = int(text)
    if value < low or value > high:
        return 0, "ERR RANGE"
    return value, None


def decode_id(text):
    """Decode an entity identifier (1..15 ASCII alphanumeric chars)."""
    if not text or len(text) > MAX_ID_LEN:
        return "", "ERR ARG"
    for ch in text:
        if not (ch.isascii() and ch.isalnum()):
            return "", "ERR ARG"
    return text, None


def decode_enum(text, allowed):
    """Decode a canonical lowercase token from a fixed vocabulary."""
    if text not in allowed:
        return "", "ERR TYPE"
    return text, None


def decode_cats(text, categories):
    """Decode a comma separated category list, or the literal none."""
    if text == "none":
        return (), None
    picked = []
    for part in text.split(","):
        if part not in categories or part in picked:
            return (), "ERR ARG"
        picked.append(part)
    if not picked or len(picked) > len(categories):
        return (), "ERR ARG"
    return tuple(picked), None
