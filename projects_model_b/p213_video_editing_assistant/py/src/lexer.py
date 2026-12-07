"""Strict line tokenizer and typed field decoders."""


class LexError(Exception):
    """Protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split a non-blank line into command and unique key=value pairs."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    pairs = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("ARG")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return command, pairs


def parse_int(pairs, key, required=True, default=0):
    """Decode a strict non-negative decimal integer."""
    raw = pairs.get(key)
    if raw is None:
        if required:
            raise LexError("ARG")
        return default
    body = raw[1:] if raw.startswith("+") else raw
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(body)
    if value > 1000000000:
        raise LexError("RANGE")
    return value


def parse_id(pairs):
    """Decode a bounded, safe clip identifier."""
    raw = pairs.get("id")
    if raw is None or len(raw) > 24:
        raise LexError("ARG")
    if not all(ch.isalnum() or ch in "_-" for ch in raw):
        raise LexError("ARG")
    return raw


def parse_enum(pairs, key, allowed, required=True, default=None):
    """Decode an enumerated lowercase token."""
    raw = pairs.get(key)
    if raw is None:
        if required:
            raise LexError("ARG")
        return default
    value = raw.lower()
    if value not in allowed:
        raise LexError("ARG")
    return value


def require_range(value, low, high):
    """Validate an inclusive numeric bound."""
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def reject_keys(pairs, allowed):
    """Reject unknown or repeated semantic fields."""
    if any(key not in allowed for key in pairs):
        raise LexError("ARG")
