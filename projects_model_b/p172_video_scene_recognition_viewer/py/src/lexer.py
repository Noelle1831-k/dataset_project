"""Token and field decoding helpers for the scene protocol."""

_ID_OK = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize_line(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_fields(tokens):
    """Decode key=value tokens, returning None for malformed or duplicate keys."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None
        fields[key] = value
    return fields


def parse_int(text):
    """Parse a strict decimal integer without floating-point conversion."""
    if text is None or text == "":
        return None
    if text[0] == "-":
        body = text[1:]
        sign = -1
    else:
        body = text
        sign = 1
    if not body or not body.isdigit():
        return None
    try:
        return sign * int(body)
    except ValueError:
        return None


def parse_bounded(text, low, high):
    """Parse an integer and enforce an inclusive range."""
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_ident(text, limit):
    """Validate a compact identifier or label."""
    if text is None or not (1 <= len(text) <= limit):
        return False
    for char in text:
        if char not in _ID_OK:
            return False
    return True


def no_extra_fields(fields, allowed):
    """Return true when every supplied field is in the allowed set."""
    for key in fields:
        if key not in allowed:
            return False
    return True
