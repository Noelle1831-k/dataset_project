"""Line tokenization and typed argument validation for the puzzle CLI."""

import re

class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail)
        self.code = code


def lex_line(raw):
    """Tokenize a non-blank input line into a command and key/value map."""
    line = raw.strip()
    if not line:
        return None
    parts = line.split()
    command = parts[0].upper()
    if re.fullmatch(r"[A-Z][A-Z0-9_]*", command) is None:
        raise LexError("BAD_SYNTAX", "command")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("BAD_SYNTAX", "token")
        key, value = token.split("=", 1)
        if not key or not value or re.fullmatch(r"[a-z][a-z0-9_]*", key) is None:
            raise LexError("BAD_SYNTAX", "key")
        if key in args:
            raise LexError("BAD_SYNTAX", "duplicate")
        args[key] = value
    return command, args


def ensure_keys(args, allowed):
    """Reject keys that the selected command does not understand."""
    for key in args:
        if key not in allowed:
            raise LexError("BAD_ARG", key)


def parse_int(args, key, required=False, default=None, low=None, high=None):
    """Decode a strict base-ten integer and enforce inclusive bounds."""
    if key not in args:
        if required:
            raise LexError("BAD_ARG", key)
        return default
    raw = args[key]
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    if not body.isdigit():
        raise LexError("BAD_VALUE", key)
    value = int(raw)
    if low is not None and value < low:
        raise LexError("BAD_VALUE", key)
    if high is not None and value > high:
        raise LexError("BAD_VALUE", key)
    return value


def parse_enum(args, key, choices, required=False, default=None):
    """Decode one of a fixed set of lower-case symbolic values."""
    if key not in args:
        if required:
            raise LexError("BAD_ARG", key)
        return default
    value = args[key]
    if value not in choices:
        raise LexError("BAD_VALUE", key)
    return value
