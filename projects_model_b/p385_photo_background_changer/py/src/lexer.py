"""Lexical decoding and strict argument validation for the photo CLI."""
import re


class CommandError(Exception):
    """Carries a stable protocol error code through the command pipeline."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParsedLine:
    """A command word plus decoded key/value argument pairs."""

    def __init__(self, command, pairs):
        self.command = command
        self.pairs = pairs

    def get(self, key, default=None):
        return self.pairs.get(key, default)


TOKEN_RE = re.compile(r"^[A-Za-z0-9_-]+$")
INT_RE = re.compile(r"^[+-]?[0-9]{1,18}$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")


def tokenize(line):
    """Split a line and reject malformed command or argument tokens."""
    parts = line.strip().split()
    if not parts:
        raise CommandError("SYNTAX")
    command = parts[0]
    if not TOKEN_RE.match(command) or command != command.upper():
        raise CommandError("SYNTAX")
    pairs = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise CommandError("SYNTAX")
        key, value = part.split("=", 1)
        if not KEY_RE.match(key) or not value or not TOKEN_RE.match(value):
            raise CommandError("SYNTAX")
        if key in pairs:
            raise CommandError("ARG")
        pairs[key] = value
    return ParsedLine(command, pairs)


def decode_int(value, low, high):
    """Decode a bounded signed decimal integer, mapping failures to codes."""
    if value is None or not INT_RE.match(value):
        raise CommandError("ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise CommandError("RANGE")
    return number


def decode_enum(value, allowed):
    """Accept only a member of a declared token set."""
    if value is None or value not in allowed:
        raise CommandError("ARG")
    return value


def check_keys(pairs, allowed):
    """Reject unknown arguments before any repository or journal mutation."""
    for key in pairs:
        if key not in allowed:
            raise CommandError("ARG")
    return pairs


def require_keys(pairs, required):
    """Ensure every mandatory field is present."""
    for key in required:
        if key not in pairs:
            raise CommandError("ARG")
    return pairs
