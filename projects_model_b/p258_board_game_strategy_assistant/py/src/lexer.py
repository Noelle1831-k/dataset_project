"""Lexical helpers for the line-oriented strategy protocol."""

import re

ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
INT_PATTERN = re.compile(r"^[+-]?[0-9]+$")
TOKEN_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,31}$")


class LexError(Exception):
    """A recoverable protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_command(line):
    """Split a raw line into an upper-case command and value tokens."""
    pieces = line.strip().split()
    if not pieces:
        raise LexError("SYNTAX")
    return pieces[0].upper(), pieces[1:]


def parse_fields(tokens):
    """Decode whitespace-separated key=value tokens into a dictionary."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return fields


def parse_int(text, low, high, code="BAD_ARG"):
    """Parse a bounded decimal integer, rejecting non-canonical numerals."""
    if not INT_PATTERN.fullmatch(text):
        raise LexError(code)
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("BOUNDS" if code == "BAD_ARG" else code)
    return value


def parse_id(text):
    """Validate and return a unit identifier."""
    if not ID_PATTERN.fullmatch(text):
        raise LexError("BAD_ARG")
    return text


def parse_token(text):
    """Validate a short theater or mode token."""
    if not TOKEN_PATTERN.fullmatch(text):
        raise LexError("BAD_ARG")
    return text


def require(fields, names):
    """Ensure every requested field is present exactly once."""
    for name in names:
        if name not in fields:
            raise LexError("BAD_ARG")
    return fields


def optional_int(fields, name, default, low, high):
    """Read an optional bounded integer field."""
    if name not in fields:
        return default
    return parse_int(fields[name], low, high)


def optional_token(fields, name, default, allowed=None):
    """Read an optional token field and optionally constrain its value."""
    if name not in fields:
        return default
    value = parse_token(fields[name])
    if allowed is not None and value not in allowed:
        raise LexError("BAD_ARG")
    return value
