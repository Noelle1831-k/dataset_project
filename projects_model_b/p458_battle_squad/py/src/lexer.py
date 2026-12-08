"""Line tokenizer and typed field decoder for the Battle Squad protocol."""
import string

ROLES = ("vanguard", "ranger", "medic")
NAME_CHARS = set(string.ascii_letters + string.digits + "_-")
MAX_UNITS = 512


class LexError(Exception):
    """A protocol rejection carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line, returning None for a blank line."""
    text = line.strip()
    if not text:
        return None
    return text.split()


def split_fields(tokens):
    """Decode whitespace-separated key=value fields."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX")
        key = key.lower()
        if key in fields:
            raise LexError("DUPLICATE")
        fields[key] = value
    return fields


def require_keys(fields, allowed):
    """Reject any field outside the command's allow-list."""
    for key in fields:
        if key not in allowed:
            raise LexError("UNKNOWN")


def decode_int(fields, key, low, high, required=True, default=0):
    """Decode a bounded base-10 integer without locale or float effects."""
    if key not in fields:
        if required:
            raise LexError("MISSING")
        return default
    raw = fields[key]
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    if not body or any(ch not in "0123456789" for ch in body):
        raise LexError("VALUE")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("VALUE")
    return value


def decode_text(fields, key, limit, required=True):
    """Decode an identifier-like text field with a bounded length."""
    if key not in fields:
        if required:
            raise LexError("MISSING")
        return ""
    value = fields[key]
    if len(value) < 1 or len(value) > limit:
        raise LexError("VALUE")
    if any(ch not in NAME_CHARS for ch in value):
        raise LexError("VALUE")
    return value


def decode_id(fields, key="id", required=True):
    """Decode a unit identifier."""
    return decode_text(fields, key, 16, required)


def decode_role(fields, key="role", required=True):
    """Decode and normalize a squad role."""
    if key not in fields:
        if required:
            raise LexError("MISSING")
        return "vanguard"
    value = fields[key].lower()
    if value not in ROLES:
        raise LexError("VALUE")
    return value
