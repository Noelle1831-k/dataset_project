"""Line tokenizer and primitive argument validators."""

import re

INT_RE = re.compile(r"^-?\d+$")
MAX_LINE = 4096
MAX_TOKENS = 24


class LexError(Exception):
    """Raised when a command line is structurally invalid."""


def tokenize(line):
    """Return (upper command, lower-case key map) or raise LexError."""
    text = line.strip()
    if not text or text.startswith("#"):
        return None
    if len(text) > MAX_LINE:
        raise LexError("SYNTAX")
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not re.match(r"^[A-Z][A-Z0-9_]*$", command):
        raise LexError("SYNTAX")
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value or not re.match(r"^[a-z][a-z0-9_]*$", key):
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def require_keys(args, required, optional=()):
    """Validate exact argument-key sets and raise LexError on mismatch."""
    allowed = set(required) | set(optional)
    if set(args) - allowed or any(key not in args for key in required):
        raise LexError("BAD_ARG")
    return dict(args)


def decode_int(value, low, high):
    """Decode a bounded decimal integer without accepting signs or spaces."""
    if not isinstance(value, str) or not INT_RE.match(value):
        raise LexError("BAD_ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise LexError("BAD_ARG")
    return number


def decode_enum(value, choices):
    """Decode an upper-case enum token against a fixed choice set."""
    if not isinstance(value, str):
        raise LexError("BAD_ARG")
    token = value.upper()
    if token not in choices:
        raise LexError("BAD_ARG")
    return token


def decode_identifier(value, max_len=24):
    """Decode a bounded alphanumeric identifier with underscore or dash."""
    if not isinstance(value, str) or not (1 <= len(value) <= max_len):
        raise LexError("BAD_ARG")
    if not re.match(r"^[A-Za-z0-9_-]+$", value):
        raise LexError("BAD_ARG")
    return value
