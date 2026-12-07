"""Strict line tokenizer and scalar decoders for the traffic CLI."""

MAX_U64 = 1000000


class LexError(Exception):
    """A rejected line with a stable machine-readable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line into an uppercase verb and unique key/value pairs."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    verb = parts[0].upper()
    if not verb.isalpha():
        raise LexError("SYNTAX")
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key.isalpha() or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("ARG")
        fields[key] = value
    return verb, fields


def decode_uint(text, maximum=MAX_U64):
    """Decode an unsigned decimal integer without signs, spaces, or floats."""
    if not text.isdigit():
        raise LexError("ARG")
    value = int(text, 10)
    if value < 0 or value > maximum:
        raise LexError("ARG")
    return value


def decode_id(text):
    """Validate the compact identifier alphabet used by network assets."""
    if not (1 <= len(text) <= 16):
        raise LexError("ARG")
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            raise LexError("ARG")
    return text


def require(fields, key):
    """Return a required field or raise a recoverable argument error."""
    if key not in fields:
        raise LexError("ARG")
    return fields[key]


def reject_extra(fields, allowed):
    """Reject unknown keys so typos cannot silently change state."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")
