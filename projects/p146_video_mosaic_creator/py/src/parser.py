"""Line tokenizers and strict scalar validation for the mosaic CLI."""

import re

_INT_RE = re.compile(r"^[+-]?[0-9]+$")
_ID_RE = re.compile(r"^[A-Za-z0-9_-]+$")


class CommandError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one input line on arbitrary whitespace."""
    return line.strip().split()


def valid_id(text):
    """IDs are bounded and contain only portable token characters."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > 24:
        return False
    return _ID_RE.match(text) is not None


def parse_int(text, low, high):
    """Parse a decimal integer and enforce an inclusive range."""
    if text is None or _INT_RE.match(text) is None:
        raise CommandError("ARGS")
    try:
        value = int(text, 10)
    except ValueError:
        raise CommandError("ARGS")
    if value < low or value > high:
        raise CommandError("RANGE")
    return value


def parse_count(text, low, high):
    """Parse a non-negative count used by query and rank windows."""
    return parse_int(text, low, high)


def expect_argc(tokens, count):
    """Validate exact arity after the command token."""
    if len(tokens) - 1 != count:
        raise CommandError("SYNTAX")


def expect_id(text):
    """Return a validated identifier or raise a protocol error."""
    if not valid_id(text):
        raise CommandError("ARGS")
    return text
