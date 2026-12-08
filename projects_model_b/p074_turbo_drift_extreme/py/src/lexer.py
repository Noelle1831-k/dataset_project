"""Line tokenizer and typed argument decoders for the drift CLI."""

MAX_IDENT = 12


class LexError(Exception):
    """Raised when a command line has malformed syntax or an out-of-range value."""


def tokenize(line):
    """Split a physical line into whitespace-delimited tokens."""
    return [part for part in line.strip().split() if part]


def is_ident(value):
    """Accept short alphanumeric/underscore identifiers without a leading rule."""
    if value is None or not 1 <= len(value) <= MAX_IDENT:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
    return all(ch in allowed for ch in value)


def parse_int(value, low, high):
    """Decode a base-10 integer and enforce inclusive bounds."""
    if value is None or value == "":
        raise LexError("missing integer")
    sign = 1
    body = value
    if body[0] in "+-":
        sign = -1 if body[0] == "-" else 1
        body = body[1:]
    if not body or not body.isdigit():
        raise LexError("not an integer")
    number = sign * int(body, 10)
    if number < low or number > high:
        raise LexError("integer out of range")
    return number


def parse_fields(tokens):
    """Parse unique key=value tokens into a dictionary."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("expected key=value")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in fields:
            raise LexError("bad field")
        fields[key] = value
    return fields


def require_keys(fields, required, optional=()):
    """Reject missing required keys and unknown extra keys."""
    allowed = set(required) | set(optional)
    if set(fields) - allowed or any(key not in fields for key in required):
        raise LexError("field set mismatch")
    return fields
