"""Line tokenizer and typed field decoders for the planner protocol."""
import re

_INT_RE = re.compile(r"[+-]?\d+")
_STOP_WORDS = {"EXIT", "QUIT"}


class LexError(Exception):
    """Carries the stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_word(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def tokenize(line):
    """Split a physical input line into non-empty whitespace tokens."""
    return line.strip().split()


def decode_command(tokens):
    """Decode command name and unique key=value fields."""
    if not tokens:
        raise LexError("BAD_SYNTAX")
    name = tokens[0].upper()
    if name in _STOP_WORDS:
        if len(tokens) != 1:
            raise LexError("BAD_ARG")
        return name, {}
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise LexError("BAD_SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("BAD_SYNTAX")
        fields[key.lower()] = value
    return name, fields


def require_fields(fields, required, optional=()):
    """Reject missing, empty or unknown fields deterministically."""
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("BAD_ARG")
    for key in required:
        if key not in fields:
            raise LexError("BAD_ARG")


def parse_int(token, low, high):
    """Parse a base-10 integer within inclusive bounds."""
    if not _INT_RE.fullmatch(token):
        raise LexError("BAD_ARG")
    try:
        value = int(token, 10)
    except ValueError:
        raise LexError("BAD_ARG")
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def parse_word(token):
    """Parse a bounded protocol-safe identifier or label."""
    if not _is_word(token):
        raise LexError("BAD_ARG")
    return token
