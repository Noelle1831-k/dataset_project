"""Tokenization and typed decoding for the festival planner line protocol."""
import re

MAX_TOKEN = 64
INT_RE = re.compile(r"[+-]?[0-9]+$")
KEY_RE = re.compile(r"[a-z][a-z0-9_]*$")


class LexError(Exception):
    """Raised when a line cannot be decoded as key=value tokens."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParsedLine:
    """A command word plus an insertion-ordered argument dictionary."""

    def __init__(self, command, args):
        self.command = command
        self.args = args

    def has(self, key):
        return key in self.args

    def get(self, key):
        return self.args.get(key)

    def integer(self, key, low, high):
        raw = self.args.get(key)
        if raw is None or not INT_RE.fullmatch(raw):
            raise LexError("ARG")
        value = int(raw)
        if value < low or value > high:
            raise LexError("ARG")
        return value


def parse_line(text):
    """Parse one non-blank protocol line or raise LexError."""
    tokens = text.strip().split()
    if not tokens:
        raise LexError("SYNTAX")
    command = tokens[0].upper()
    if not re.fullmatch(r"[A-Z]+", command):
        raise LexError("COMMAND")
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_RE.fullmatch(key) or not value or len(value) > MAX_TOKEN:
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return ParsedLine(command, args)


def require_args(parsed, keys):
    """Ensure every named key is present, raising ARG otherwise."""
    for key in keys:
        if not parsed.has(key):
            raise LexError("ARG")


def reject_unknown(parsed, allowed):
    """Reject any argument outside the command's declared vocabulary."""
    for key in parsed.args:
        if key not in allowed:
            raise LexError("ARG")
