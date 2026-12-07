"""Token and scalar validation for the lyric protocol."""


class LexError(Exception):
    """A protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line into an uppercase verb and key=value fields."""
    text = line.strip()
    if not text:
        return "", {}, False
    parts = text.split()
    verb = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("ARG")
        fields[key] = value
    return verb, fields, True


def text_arg(fields, name, required=True, limit=32):
    """Return a validated identifier-like text field."""
    value = fields.get(name)
    if value is None:
        if required:
            raise LexError("ARG")
        return None
    if len(value) > limit:
        raise LexError("ARG")
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            raise LexError("ARG")
    return value


def int_arg(fields, name, low, high, required=True):
    """Parse an unsigned decimal integer inside an inclusive range."""
    value = fields.get(name)
    if value is None:
        if required:
            raise LexError("ARG")
        return None
    if not value.isascii() or not value.isdigit():
        raise LexError("ARG")
    number = int(value)
    if number < low or number > high:
        raise LexError("ARG")
    return number


def allowed_arg(fields, name, allowed, required=True, default=None):
    """Parse a lower-case enum field and return its canonical spelling."""
    value = fields.get(name)
    if value is None:
        if required:
            raise LexError("ARG")
        return default
    lowered = value.lower()
    if lowered not in allowed:
        raise LexError("ARG")
    return lowered


def reject_unknown(fields, allowed):
    """Reject fields not declared by a command."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")
