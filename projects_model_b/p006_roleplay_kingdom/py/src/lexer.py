"""Strict whitespace tokenizer for the kingdom command protocol."""
import string

MAX_LEN = 32
ALLOWED = set(string.ascii_letters + string.digits + "_-")


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def valid_atom(text, limit=MAX_LEN):
    """Return True when text is a safe single protocol atom."""
    return bool(text) and len(text) <= limit and all(ch in ALLOWED for ch in text)


def parse_uint(text):
    """Parse a non-negative decimal integer without float helpers."""
    if not text or not text.isdigit():
        raise LexError("SYNTAX")
    value = int(text)
    if value > 2000000000:
        raise LexError("BAD_ARG")
    return value


def tokenize(line):
    """Split a line into an uppercase verb and its key=value map."""
    stripped = line.strip()
    if not stripped:
        return None
    parts = stripped.split()
    verb = parts[0]
    if "=" in verb or not valid_atom(verb, 16) or verb != verb.upper():
        raise LexError("SYNTAX")
    params = {}
    for raw in parts[1:]:
        if raw.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = raw.split("=")
        if not valid_atom(key, 16) or not value or not valid_atom(value):
            raise LexError("SYNTAX")
        if key in params:
            raise LexError("SYNTAX")
        params[key] = value
    return verb, params


def expect_keys(params, required, optional=()):
    """Validate presence and reject unknown parameters."""
    for key in required:
        if key not in params:
            raise LexError("SYNTAX")
    for key in params:
        if key not in required and key not in optional:
            raise LexError("SYNTAX")
