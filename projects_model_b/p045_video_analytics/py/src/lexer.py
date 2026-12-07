"""Tokenizer and typed decoders shared by every protocol handler."""

MAX_FIELDS = 12
LABEL_LEN = 16
LABEL_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class LexError(Exception):
    """Carries a stable error code and offending field for the router."""

    def __init__(self, code, field="", extra=""):
        super().__init__(code)
        self.code = code
        self.field = field
        self.extra = extra

    def render(self):
        """Render the exact stdout line for this failure."""
        return self.code + (" " + self.extra if self.extra else "")


def split_fields(line):
    """Split a raw line into an upper-case command and key=value fields."""
    parts = line.split()
    if not parts:
        raise LexError("ERR SYNTAX")
    cmd = parts[0].upper()
    if not cmd.isalpha():
        raise LexError("ERR SYNTAX")
    fields = {}
    for token in parts[1:]:
        key, sep, raw = token.partition("=")
        if sep != "=" or not key or not raw:
            raise LexError("ERR SYNTAX")
        if key != key.lower() or key in fields:
            raise LexError("ERR SYNTAX")
        fields[key] = raw
    if len(fields) > MAX_FIELDS:
        raise LexError("ERR SYNTAX")
    return cmd, fields


def decode_int(raw, low, high, field):
    """Decode a base-10 integer and enforce inclusive bounds."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        raise LexError("ERR BAD_ARG", field, "field=" + field)
    value = int(raw)
    if value < low or value > high:
        raise LexError("ERR BAD_ARG", field, "field=" + field)
    return value


def decode_label(raw, field):
    """Decode a short identifier of letters, digits, dash or underscore."""
    if not 1 <= len(raw) <= LABEL_LEN:
        raise LexError("ERR BAD_ARG", field, "field=" + field)
    for ch in raw:
        if ch not in LABEL_CHARS:
            raise LexError("ERR BAD_ARG", field, "field=" + field)
    return raw


def check_keys(fields, allowed):
    """Reject any field name outside the command vocabulary."""
    for key in fields:
        if key not in allowed:
            raise LexError("ERR SYNTAX")


def take(fields, key):
    """Return a required field value, or raise a syntax error."""
    if key not in fields:
        raise LexError("ERR SYNTAX")
    return fields[key]
