"""Line tokenizer and typed decoders for the SportsShotTracker protocol."""

import re

_ID_RE = re.compile(r"^[A-Za-z0-9_.-]+$")
_CMD_RE = re.compile(r"^[A-Z][A-Z]*$")
MAX_ID_LEN = 24


class LexError(Exception):
    """Decoding failure carrying a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line into a command word plus a key/value map."""
    parts = line.strip().split()
    if not parts:
        raise LexError("BAD_SYNTAX")
    head = parts[0]
    if "=" in head or not _CMD_RE.match(head):
        raise LexError("BAD_SYNTAX")
    args = {}
    for part in parts[1:]:
        if "=" not in part:
            raise LexError("BAD_SYNTAX")
        key, _, value = part.partition("=")
        if not key or not value or key in args:
            raise LexError("BAD_SYNTAX")
        args[key] = value
    return head, args


def decode_int(value, low, high):
    """Decode a sign-free decimal token inside an inclusive range."""
    if not value or not value.isascii() or not value.isdigit():
        raise LexError("BAD_ARG")
    if len(value) > 12:
        raise LexError("RANGE")
    number = int(value, 10)
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def decode_id(value):
    """Validate an entity identifier (athlete id or name token)."""
    if not value or len(value) > MAX_ID_LEN or not _ID_RE.match(value):
        raise LexError("BAD_ARG")
    return value


def decode_choice(value, allowed):
    """Validate a token against a fixed lowercase domain vocabulary."""
    if value not in allowed:
        raise LexError("BAD_ARG")
    return value


def require(args, key, allowed_extra=()):
    """Fetch a mandatory token and reject unexpected keys."""
    for present in args:
        if present not in allowed_extra and present != key:
            raise LexError("BAD_ARG")
    if key not in args:
        raise LexError("BAD_ARG")
    return args[key]


def check_keys(args, allowed):
    """Reject any token key that the command does not understand."""
    for key in args:
        if key not in allowed:
            raise LexError("BAD_ARG")


def optional(args, key):
    """Return an optional token value or None."""
    return args.get(key)
