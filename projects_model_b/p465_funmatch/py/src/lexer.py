"""Whitespace line lexer and strict scalar decoders for the FunMatch protocol."""

MAX_FIELD_COUNT = 7


class LexError(ValueError):
    """Carries the stable public error code for malformed input."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one line into an uppercase command and a key/value mapping."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    fields = {}
    if len(parts) - 1 > MAX_FIELD_COUNT:
        raise LexError("SYNTAX")
    for chunk in parts[1:]:
        if "=" not in chunk:
            raise LexError("SYNTAX")
        key, value = chunk.split("=", 1)
        key = key.strip().lower()
        value = value.strip()
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_uint(text):
    """Decode a bounded non-negative decimal integer without sign ambiguity."""
    if not text or not text.isdigit():
        raise LexError("ARG")
    value = int(text)
    if value > 2_000_000_000:
        raise LexError("ARG")
    return value


def require(fields, key):
    """Fetch a mandatory field or raise the generic argument error."""
    if key not in fields:
        raise LexError("ARG")
    return fields[key]


def allow_only(fields, names):
    """Reject any field not explicitly accepted by the current command."""
    for key in fields:
        if key not in names:
            raise LexError("ARG")


def lowercase_value(fields, key):
    """Return a lowercased field value while preserving missing-key errors."""
    return require(fields, key).lower()
