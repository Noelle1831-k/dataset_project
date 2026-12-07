"""Tokenizer and strict numeric decoders for the Tile Placer protocol."""

import re

COMMANDS = frozenset({
    "INIT", "PLACE", "REMOVE", "ROLLBACK", "LEADERBOARD", "INSPECT", "EXIT",
    "QUIT",
})
INT_PATTERN = re.compile(r"^-?[0-9]+$")


class LexError(Exception):
    """Protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a physical input line into non-empty whitespace tokens."""
    return line.strip().split()


def parse_line(line):
    """Parse a command and its unique key=value fields."""
    parts = tokenize(line)
    if not parts:
        return None
    command = parts[0].upper()
    if command not in COMMANDS:
        raise LexError("CMD")
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def allow_only(fields, allowed):
    """Reject any field outside the command's small key vocabulary."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")


def has(fields, key):
    """Return whether a parsed field is present."""
    return key in fields


def decode_int(fields, key, default=None):
    """Decode one base-10 signed integer, without permissive coercion."""
    if key not in fields:
        if default is None:
            raise LexError("ARG")
        return default
    raw = fields[key]
    if not INT_PATTERN.match(raw):
        raise LexError("TYPE")
    return int(raw)


def require_keys(fields, keys):
    """Require every named field to be present."""
    for key in keys:
        if key not in fields:
            raise LexError("ARG")


def in_range(value, low, high):
    """Raise a range error when an integer leaves its documented interval."""
    if value < low or value > high:
        raise LexError("RANGE")
