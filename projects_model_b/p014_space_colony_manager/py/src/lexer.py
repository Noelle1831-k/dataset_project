"""Token decoding and strict integer validation for the colony protocol."""
import re

_INT_RE = re.compile(r"^-?[0-9]+$")


class ParseError(Exception):
    """Raised when a protocol line cannot be split into command arguments."""

    def __init__(self, message):
        super().__init__(message)
        self.message = message


def decode_line(line):
    """Return (command, args) or None for a blank line."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or value == "" or key in args:
            raise ParseError("SYNTAX")
        args[key] = value
    return command, args


def decode_int(text, low=None, high=None):
    """Parse a strict decimal integer and enforce inclusive bounds."""
    if not isinstance(text, str) or _INT_RE.match(text) is None:
        return None
    value = int(text)
    if low is not None and value < low:
        return None
    if high is not None and value > high:
        return None
    return value


def require_keys(args, allowed):
    """Reject unknown argument names without consuming values."""
    for key in args:
        if key not in allowed:
            raise ParseError("ARG")
    return True
