"""Strict line tokenizer and typed value decoders for the SafeGuard console."""

KEY_CHARS = frozenset("abcdefghijklmnopqrstuvwxyz")
ID_CHARS = frozenset(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
)
MAX_ID_LEN = 16
MAX_FIELDS = 4


class Tokens:
    """A parsed command word plus its ordered key/value fields."""

    __slots__ = ("command", "fields")

    def __init__(self, command, fields):
        self.command = command
        self.fields = fields


def is_key(text):
    """Field names are short lowercase ASCII words only."""
    if len(text) < 1 or len(text) > 12:
        return False
    for ch in text:
        if ch not in KEY_CHARS:
            return False
    return True


def tokenize(line):
    """Split one line into a Tokens object, or None on any syntax problem."""
    parts = line.split()
    if not parts:
        return None
    command = parts[0].upper()
    if len(parts) - 1 > MAX_FIELDS:
        return None
    fields = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            return None
        key, value = part.split("=", 1)
        if not is_key(key) or not value or key in fields:
            return None
        fields[key] = value
    return Tokens(command, fields)


def check_shape(fields, allowed, required):
    """Return None when the field set matches, otherwise an ERR code."""
    for key in fields:
        if key not in allowed:
            return "SYNTAX"
    for key in required:
        if key not in fields:
            return "SYNTAX"
    return None


def decode_id(text):
    """Decode a device identifier, rejecting empty or over-long values."""
    if not text or len(text) > MAX_ID_LEN:
        return None
    for ch in text:
        if ch not in ID_CHARS:
            return None
    return text


def decode_int(text):
    """Decode a canonical non-negative decimal integer, else None."""
    if not text or len(text) > 9:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    if len(text) > 1 and text[0] == "0":
        return None
    return int(text)
