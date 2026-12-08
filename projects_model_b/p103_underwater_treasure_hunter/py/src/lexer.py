"""Strict whitespace tokens and decimal integer decoding."""

MAX_I64 = 9223372036854775807


def tokenize(line):
    """Split a protocol line into non-empty whitespace tokens."""
    return [part for part in line.strip().split() if part]


def parse_int(text):
    """Decode an optionally negative base-10 integer without float fallback."""
    if text is None or text == "" or text == "+" or text == "-":
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body.isdigit():
        return None
    value = int(text)
    if value < -MAX_I64 or value > MAX_I64:
        return None
    return value


def parse_kv(tokens):
    """Decode trailing key=value tokens into a dictionary."""
    result = {}
    for token in tokens:
        if "=" not in token:
            return None, token
        key, value = token.split("=", 1)
        if not key or key in result:
            return None, token
        result[key] = value
    return result, None


def int_field(fields, key, default, low, high):
    """Read a bounded integer field, distinguishing missing from malformed."""
    if key not in fields:
        return default
    value = parse_int(fields[key])
    if value is None or value < low or value > high:
        return None
    return value


def reject_extra(fields, allowed):
    """Return an unexpected key, or None when every key is allowed."""
    for key in fields:
        if key not in allowed:
            return key
    return None
