"""Line tokenization and typed argument decoding for the budget protocol."""

MAX_MONEY = 10 ** 12


class LexError(Exception):
    """A protocol error carrying a stable public error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail)
        self.code = code


def _valid_name(value, limit):
    if not value or len(value) > limit:
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def tokenize(line):
    """Split a physical line into a command and raw key=value fields."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("E_SYNTAX", "field token")
        key, value = token.split("=", 1)
        if not key or not value or not key.isascii() or not key.islower():
            raise LexError("E_SYNTAX", "field shape")
        if key in fields:
            raise LexError("E_ARG", "duplicate field")
        fields[key] = value
    return parts[0].upper(), fields


def require_fields(fields, required=(), optional=()):
    """Reject unknown or missing keys while preserving original values."""
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("E_ARG", "unknown field")
    for key in required:
        if key not in fields:
            raise LexError("E_ARG", "missing field")
    return fields


def decode_int(fields, key, minimum=-MAX_MONEY, maximum=MAX_MONEY, default=None):
    """Decode a strict base-10 integer with inclusive bounds."""
    if key not in fields:
        if default is not None:
            return default
        raise LexError("E_ARG", "missing integer")
    raw = fields[key]
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    if not body or not body.isascii() or not body.isdigit():
        raise LexError("E_TYPE", "integer")
    value = int(raw, 10)
    if value < minimum or value > maximum:
        raise LexError("E_ARG", "integer range")
    return value


def decode_id(fields, key="id"):
    """Decode and validate an entity identifier."""
    if key not in fields:
        raise LexError("E_ARG", "missing id")
    value = fields[key]
    if not _valid_name(value, 24):
        raise LexError("E_ARG", "id syntax")
    return value


def decode_category(fields, key="category"):
    """Decode a category label, preserving its case."""
    if key not in fields:
        raise LexError("E_ARG", "missing category")
    value = fields[key]
    if not _valid_name(value, 20):
        raise LexError("E_ARG", "category syntax")
    return value


def decode_enum(fields, key, choices):
    """Decode a case-insensitive enumerated word."""
    if key not in fields:
        raise LexError("E_ARG", "missing enum")
    value = fields[key].lower()
    if value not in choices:
        raise LexError("E_ARG", "enum value")
    return value
