"""Line tokenizer and strict scalar decoders for the guild protocol."""
import re

INT_RE = re.compile(r"^-?[0-9]+$")
KEY_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")
ID_RE = re.compile(r"^[A-Za-z0-9_]{1,10}$")
INT_LIMIT = 1_000_000_000


class LexError(Exception):
    """Protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_int(value, low, high, code="BAD_ARG"):
    """Decode a bounded base-10 integer without accepting decorations."""
    if value is None or not INT_RE.match(value):
        raise LexError(code)
    number = int(value)
    if number < low or number > high:
        raise LexError(code)
    return number


def parse_id(value):
    """Validate a short identifier used by registry keys."""
    if value is None or not ID_RE.match(value):
        raise LexError("BAD_ARG")
    return value


def parse_line(line):
    """Return (command, arguments) or None for blank/comment lines."""
    text = line.strip()
    if not text or text.startswith("#"):
        return None
    tokens = text.split()
    command = tokens[0]
    if not command.isalpha() or not command.isupper():
        raise LexError("UNKNOWN_CMD")
    if len(tokens) > 9:
        raise LexError("BAD_ARG")
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("BAD_ARG")
        key, value = token.split("=")
        if not KEY_RE.match(key) or not value:
            raise LexError("BAD_ARG")
        if key in args:
            raise LexError("BAD_ARG")
        args[key] = value
    return command, args


def require_keys(args, required, optional=()):
    """Reject both missing required keys and unknown extra keys."""
    allowed = set(required) | set(optional)
    if any(key not in args for key in required):
        raise LexError("BAD_ARG")
    if any(key not in allowed for key in args):
        raise LexError("BAD_ARG")


def literal(value, choices, code="BAD_ARG"):
    """Decode a canonical lower-case token from a fixed vocabulary."""
    if value not in choices:
        raise LexError(code)
    return value
