"""Line tokenizer and typed field decoders for the doodle CLI."""


class LexError(Exception):
    """A recoverable line-level syntax or argument error."""

    def __init__(self, code="SYNTAX"):
        super().__init__(code)
        self.code = code


def _valid_key(key):
    if not key or len(key) > 12:
        return False
    return all(ch.isalpha() or ch == "_" for ch in key)


def parse_line(line):
    """Return (uppercase command, field dictionary) or None for a blank line."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not _valid_key(key) or not value or key in fields or len(fields) >= 16:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def require_fields(fields, keys):
    """Fail with ARG when any required key is absent."""
    for key in keys:
        if key not in fields:
            raise LexError("ARG")


def int_field(fields, key, low, high):
    """Decode a bounded base-10 integer, rejecting signs, spaces and overflow."""
    raw = fields.get(key)
    if raw is None or not raw.isascii():
        raise LexError("ARG")
    if raw.startswith("+"):
        raw = raw[1:]
    if not raw or not raw.isdigit():
        raise LexError("ARG")
    if len(raw) > 9:
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def text_field(fields, key):
    """Read a non-empty textual field."""
    value = fields.get(key)
    if value is None:
        raise LexError("ARG")
    return value


def reject_extra(fields, allowed):
    """Reject unknown keys so typos are not silently accepted."""
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")
