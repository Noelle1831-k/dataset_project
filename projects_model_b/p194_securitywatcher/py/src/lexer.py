"""Strict token and field decoding for the SecurityWatcher line protocol."""


def split_line(line):
    """Split one protocol line and validate its uppercase command word."""
    parts = line.strip().split()
    if not parts:
        return [], "BAD_SYNTAX"
    command = parts[0]
    if not command.isalpha() or command != command.upper():
        return [], "BAD_SYNTAX"
    return parts, None


def parse_fields(tokens, allowed):
    """Decode key=value tokens into a dictionary, rejecting duplicates."""
    values = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "BAD_FIELD"
        key, value = token.split("=", 1)
        if not key or not value or key not in allowed:
            return None, "BAD_FIELD"
        if key in values:
            return None, "DUP_FIELD"
        values[key] = value
    return values, None


def parse_integer(text, low, high):
    """Parse a bounded base-10 integer without accepting odd forms."""
    if not text:
        return None, "BAD_INT"
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None, "BAD_INT"
    value = int(text)
    if value < low or value > high:
        return None, "OUT_OF_RANGE"
    return value, None


def parse_choice(text, choices):
    """Return a canonical enum member or an ERR-style code."""
    if text not in choices:
        return None, "BAD_VALUE"
    return text, None


def parse_allowed(values, keys):
    """Validate that all supplied fields are in the command allow-list."""
    if values is None:
        return "BAD_FIELD"
    if keys is not None:
        for key in values:
            if key not in keys:
                return "UNKNOWN_FIELD"
    return None
