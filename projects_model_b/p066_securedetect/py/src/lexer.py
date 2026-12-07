"""Line tokenization and scalar validation for the SecureDetect protocol."""
import re

_ID_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9_-]{0,23}$")
_WORD_RE = re.compile(r"^[A-Za-z0-9_.-]{1,32}$")
_INT_RE = re.compile(r"^-?[0-9]+$")


class LexError(ValueError):
    """A recoverable protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return (command, args) or None for a blank line."""
    text = line.strip()
    if not text:
        return None
    pieces = text.split()
    command = pieces[0].upper()
    args = {}
    for piece in pieces[1:]:
        if "=" not in piece:
            raise LexError("SYNTAX")
        key, value = piece.split("=", 1)
        key = key.lower()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("ARG_DUP")
        args[key] = value
    return command, args


def check_args(args, allowed, required):
    """Validate key presence against a command's schema."""
    for key in args:
        if key not in allowed:
            raise LexError("ARG_UNKNOWN")
    for key in required:
        if key not in args:
            raise LexError("ARG_MISSING")


def parse_int(value, low, high):
    """Parse a bounded base-10 integer with deterministic bounds errors."""
    if not _INT_RE.match(value):
        raise LexError("SYNTAX")
    number = int(value, 10)
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def parse_id(value):
    """Validate and canonicalize an entity identifier."""
    if not _ID_RE.match(value):
        raise LexError("VALUE")
    return value.upper()


def parse_word(value):
    """Validate an alphanumeric category/source token."""
    if not _WORD_RE.match(value):
        raise LexError("VALUE")
    return value


def parse_status(value):
    """Canonicalize a lifecycle status."""
    status = value.upper()
    if status not in ("OPEN", "MITIGATED", "IGNORED"):
        raise LexError("VALUE")
    return status
