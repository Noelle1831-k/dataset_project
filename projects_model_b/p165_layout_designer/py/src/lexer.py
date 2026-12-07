"""Line tokenizer and strict scalar decoders for the layout protocol."""

import re

CMD_RE = re.compile(r"^[A-Z][A-Z_]{1,15}$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]{0,15}$")
ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
INT_RE = re.compile(r"^-?[0-9]{1,6}$")


class LexError(ValueError):
    """Protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_line(line):
    """Return (command, fields) or raise LexError('SYNTAX')."""
    stripped = line.strip()
    if not stripped:
        raise LexError("SYNTAX")
    parts = stripped.split()
    command = parts[0]
    if not CMD_RE.match(command):
        raise LexError("SYNTAX")
    fields = {}
    for part in parts[1:]:
        if "=" not in part:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        if not KEY_RE.match(key) or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_int(value, name):
    """Strictly decode a bounded decimal token, with name for diagnostics."""
    if not isinstance(value, str) or not INT_RE.match(value):
        raise LexError("ARG")
    number = int(value)
    if number < -999999 or number > 999999:
        raise LexError("ARG")
    return number


def parse_id(value):
    """Validate an element identifier."""
    if not isinstance(value, str) or not ID_RE.match(value):
        raise LexError("ARG")
    return value


def parse_kind(value):
    """Validate an element kind token."""
    if value not in ("box", "text", "image"):
        raise LexError("ARG")
    return value


def parse_target(value):
    """Decode all, kind:<kind>, or id:<identifier> selector."""
    if value == "all":
        return ("all", None)
    if ":" not in value:
        raise LexError("ARG")
    prefix, operand = value.split(":", 1)
    if prefix == "kind":
        return ("kind", parse_kind(operand))
    if prefix == "id":
        return ("id", parse_id(operand))
    raise LexError("ARG")


def check_keys(fields, required, optional=()):
    """Reject absent required fields and unexpected keys."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in fields):
        raise LexError("ARG")
    if any(key not in fields for key in required):
        raise LexError("ARG")
