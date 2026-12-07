"""Line tokenization plus strict unsigned/signed integer decoding."""


class LexError(Exception):
    """A protocol syntax problem with a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one command into an uppercase-agnostic head and unique fields."""
    pieces = line.strip().split()
    if not pieces:
        return "", {}
    command = pieces[0]
    fields = {}
    for piece in pieces[1:]:
        if "=" not in piece:
            raise LexError("SYNTAX")
        key, value = piece.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def integer_text(text):
    """Accept only ASCII optional-minus decimal notation."""
    body = text[1:] if text.startswith("-") else text
    if not body:
        return False
    for char in body:
        if char < "0" or char > "9":
            return False
    return True


def read_int(fields, key, low, high, default=None, required=False):
    """Read a bounded integer field, distinguishing syntax from bad values."""
    if key not in fields:
        if required:
            raise LexError("SYNTAX")
        return default
    text = fields[key]
    if not integer_text(text):
        raise LexError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def enforce_keys(fields, allowed, required=None):
    """Reject unknown keys and verify that required keys are present."""
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")
    if required is not None:
        for key in required:
            if key not in fields:
                raise LexError("SYNTAX")


def text_field(fields, key, required=True):
    """Return a non-empty opaque token without protocol separators."""
    if key not in fields:
        if required:
            raise LexError("SYNTAX")
        return None
    value = fields[key]
    if not value or "|" in value or "=" in value:
        raise LexError("BAD_ARG")
    return value
