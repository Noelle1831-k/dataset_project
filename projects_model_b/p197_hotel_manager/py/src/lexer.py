"""Tokenization and strict scalar decoding for the hotel line protocol."""

import re

_INT_RE = re.compile(r"^[+-]?\d+$")
_ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,15}$")


class LexError(Exception):
    """Raised when a line cannot be interpreted as a command."""


def parse_line(line):
    """Return (uppercase command, key/value dict); blank lines return (None, {})."""
    text = line.strip()
    if not text:
        return None, {}
    parts = text.split()
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("expected key=value")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("bad or duplicate key")
        fields[key.lower()] = value
    return command, fields


def decode_int(raw, low, high, name):
    """Decode a bounded decimal integer without locale or float shortcuts."""
    if not isinstance(raw, str) or not _INT_RE.match(raw):
        raise LexError(f"{name} is not an integer")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError(f"{name} outside range")
    return value


def decode_id(raw, name="id"):
    """Validate a compact booking identifier."""
    if not isinstance(raw, str) or not _ID_RE.match(raw):
        raise LexError(f"{name} is invalid")
    return raw


def require_fields(fields, required):
    """Require an exact key set and return it in declaration order."""
    if set(fields) != set(required):
        raise LexError("unexpected field set")
    return [fields[name] for name in required]


def require_no_fields(fields):
    """Reject a payload attached to a nullary command."""
    if fields:
        raise LexError("command takes no arguments")
