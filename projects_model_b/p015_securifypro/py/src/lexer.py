"""Deterministic line tokenizer and typed scalar decoders."""

ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-"


def tokenize(line):
    """Split a protocol line into an uppercase command and key/value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, None
    command = parts[0]
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, value = token.split("=")
        if not key or not value:
            return None, "SYNTAX"
        if not key[0].isalpha():
            return None, "SYNTAX"
        for char in key:
            if not char.isalpha() and char != "_":
                return None, "SYNTAX"
        if key in pairs:
            return None, "SYNTAX"
        pairs[key] = value
    return (command, pairs), None


def parse_int(raw):
    """Decode a signed decimal integer without accepting float syntax."""
    if not raw:
        return None, "TYPE"
    body = raw[1:] if raw[0] == "-" else raw
    if not body or not body.isdigit():
        return None, "TYPE"
    return int(raw), None


def parse_id(raw):
    """Validate the canonical asset identifier alphabet and length."""
    if not 1 <= len(raw) <= 24:
        return None, "SYNTAX"
    for char in raw:
        if char not in ID_CHARS:
            return None, "SYNTAX"
    return raw, None


def parse_enum(raw, choices):
    """Decode an uppercase enum member with an explicit error branch."""
    value = raw.upper()
    if value not in choices:
        return None, "VALUE"
    return value, None


def reject_unknown(pairs, allowed):
    """Return a FIELD error when a caller supplied an unsupported key."""
    for key in pairs:
        if key not in allowed:
            return "FIELD"
    return None


def require_keys(pairs, required):
    """Check required keys in a stable order."""
    for key in required:
        if key not in pairs:
            return "ARG"
    return None


def parse_bounded(pairs, key, low, high, default=None):
    """Decode an optional bounded integer while preserving exact ranges."""
    if key not in pairs:
        if default is None:
            return None, "ARG"
        return default, None
    value, error = parse_int(pairs[key])
    if error is not None:
        return None, error
    if value < low or value > high:
        return None, "RANGE"
    return value, None
