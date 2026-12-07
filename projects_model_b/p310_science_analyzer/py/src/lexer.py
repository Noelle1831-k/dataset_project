"""Lexical helpers for the Science Analyzer line protocol."""
import re

INT_RE = re.compile(r"^-?[0-9]+$")
TOKEN_RE = re.compile(r"^[A-Za-z0-9_-]+$")


class LexError(Exception):
    """A recoverable protocol error carrying a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return (command, pairs) or None for a blank line."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    pairs = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, value = item.split("=", 1)
        key = key.lower()
        if not key or not value or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return command, pairs


def parse_int(raw, low, high):
    """Strictly decode a bounded decimal integer."""
    if len(raw) > 12 or not INT_RE.match(raw):
        raise LexError("ARG")
    number = int(raw)
    if number < low or number > high:
        raise LexError("ARG")
    return number


def parse_identifier(raw, maximum):
    """Decode a canonical id/group token."""
    if len(raw) > maximum or not TOKEN_RE.match(raw):
        raise LexError("ARG")
    return raw


def parse_choice(raw, choices, default=None):
    """Select one explicitly allowed token."""
    if raw is None:
        return default
    if raw not in choices:
        raise LexError("ARG")
    return raw


def ensure_keys(pairs, required=(), optional=()):
    """Reject unknown or missing fields for a command."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in pairs):
        raise LexError("ARG")
    if any(key not in pairs for key in required):
        raise LexError("ARG")
