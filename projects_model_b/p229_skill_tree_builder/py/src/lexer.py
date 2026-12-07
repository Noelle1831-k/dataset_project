"""Strict token decoding for the skill-tree line protocol."""


ALLOWED_STATES = ("learned", "maxed", "locked", "available", "all")


def tokenize(line):
    """Split a command line on whitespace without interpreting it."""
    return line.strip().split()


def parse_int(token, low, high):
    """Decode a signed base-10 integer and enforce an inclusive range."""
    if not token:
        return None
    body = token[1:] if token[0] == "-" else token
    if not body:
        return None
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > high + 1:
            return None
    if token[0] == "-":
        if body == "0" or total == 0:
            return None
        total = -total
    if total < low or total > high:
        return None
    return total


def parse_id(token):
    """Accept a compact identifier made of letters, digits, and underscores."""
    if not token or len(token) > 31:
        return None
    for ch in token:
        ok = ("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return None
    return token


def parse_state(token):
    """Validate a filter state token."""
    return token if token in ALLOWED_STATES else None


def decode_pair(token, key):
    """Decode one canonical key=value token for a named key."""
    prefix = key + "="
    if not token.startswith(prefix):
        return None
    return token[len(prefix):]
