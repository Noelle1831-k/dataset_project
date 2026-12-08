"""Lexical helpers for the Racing Challenge line protocol."""

import re

_COMMAND = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")
_KEY = re.compile(r"^[a-z][a-z0-9_]*$")
_VALUE = re.compile(r"^[A-Za-z0-9_.:+-]+$")
_INTEGER = re.compile(r"^[+-]?\d+$")


class LexError(Exception):
    """A protocol error carrying one stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one non-empty line into an uppercase command and key/value map."""
    words = line.strip().split()
    if not words:
        raise LexError("EMPTY")
    name = words[0]
    if not _COMMAND.match(name):
        raise LexError("SYNTAX")
    params = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise LexError("SYNTAX")
        key, raw = word.split("=", 1)
        if not _KEY.match(key) or not raw or not _VALUE.match(raw):
            raise LexError("SYNTAX")
        if key in params:
            raise LexError("SYNTAX")
        params[key] = raw
    return name.upper(), params


def parse_int(raw, low, high):
    """Decode a bounded base-10 integer or raise ARG/RANGE."""
    if not _INTEGER.match(raw):
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(raw):
    """Validate a compact racer identifier."""
    if not raw or len(raw) > 16 or not re.match(r"^[A-Za-z0-9_-]+$", raw):
        raise LexError("ARG")
    return raw


def parse_choice(raw, choices):
    """Return a member of choices, case-insensitively."""
    value = raw.lower()
    if value not in choices:
        raise LexError("ARG")
    return value


def require(params, keys):
    """Raise ARG when any required parameter is absent."""
    for key in keys:
        if key not in params:
            raise LexError("ARG")


def reject_extra(params, allowed):
    """Reject keys outside a command's accepted option set."""
    for key in params:
        if key not in allowed:
            raise LexError("ARG")
