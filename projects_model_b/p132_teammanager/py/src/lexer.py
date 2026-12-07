"""Tiny line lexer and strict scalar decoder for the TeamManager protocol."""

import re

IDENTITY_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
INTEGER_RE = re.compile(r"^-?[0-9]+$")


class SyntaxIssue(Exception):
    """Raised when a line or token is not well formed."""

    def __init__(self, code="SYNTAX"):
        super().__init__(code)
        self.code = code


class Command:
    """A command name plus its unique key/value fields."""

    def __init__(self, name, fields):
        self.name = name
        self.fields = fields

    def get(self, key, fallback=None):
        return self.fields.get(key, fallback)

    def only(self, allowed):
        for key in self.fields:
            if key not in allowed:
                raise SyntaxIssue("BAD_ARG")

    def require(self, keys):
        for key in keys:
            if key not in self.fields:
                raise SyntaxIssue("BAD_ARG")


def parse_line(line):
    """Split a physical input line into one Command."""
    parts = line.strip().split()
    if not parts:
        raise SyntaxIssue()
    name = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise SyntaxIssue()
        key, value = token.split("=")
        key = key.lower()
        if not key or value == "" or key in fields:
            raise SyntaxIssue()
        fields[key] = value
    return Command(name, fields)


def decode_int(text):
    """Decode a bounded base-10 integer, or return None."""
    if not INTEGER_RE.match(text):
        return None
    digits = text[1:] if text.startswith("-") else text
    if len(digits) > 9:
        return None
    return int(text)


def valid_identity(text):
    """Check the compact identifier alphabet used by player IDs."""
    return IDENTITY_RE.match(text) is not None
