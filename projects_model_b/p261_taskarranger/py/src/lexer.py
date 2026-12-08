"""Strict tokenizer and integer decoding for the TaskArranger protocol."""


class CliError(Exception):
    """Protocol failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _decimal_ok(text):
    if not text or len(text) > 24:
        return False
    start = 1 if text[0] == '-' else 0
    return start < len(text) and all('0' <= ch <= '9' for ch in text[start:])


def parse_int(text, low, high):
    """Decode a bounded base-10 integer without locale or overflow surprises."""
    if not _decimal_ok(text):
        raise CliError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise CliError("BAD_ARG")
    return value


def tokenize(line):
    """Return (upper command, key/value map), or None for a blank line."""
    parts = line.split()
    if not parts:
        return None
    command = parts[0]
    if not command.isalpha() or not command.isupper():
        raise CliError("SYNTAX")
    fields = {}
    for part in parts[1:]:
        if '=' not in part:
            raise CliError("SYNTAX")
        key, value = part.split('=', 1)
        if not key or not value or not key.replace('_', '').isalnum():
            raise CliError("SYNTAX")
        if key in fields:
            raise CliError("SYNTAX")
        fields[key] = value
    return command, fields


def require(fields, names):
    """Reject missing or surplus keys for a command's exact grammar."""
    for name in names:
        if name not in fields:
            raise CliError("BAD_ARG")
    for name in fields:
        if name not in names:
            raise CliError("BAD_ARG")


def optional(fields, names):
    """Validate that every supplied optional key belongs to the grammar."""
    for name in fields:
        if name not in names:
            raise CliError("BAD_ARG")
