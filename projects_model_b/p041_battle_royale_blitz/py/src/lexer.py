"""Tokenize and validate the line protocol."""
import re

CMD_RE = re.compile(r"^[A-Z][A-Z0-9_]*$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
INT_RE = re.compile(r"^[+-]?[0-9]{1,10}$")
CMDS = {"INIT", "REGISTER", "ACT", "ZONE", "ROLLBACK", "QUERY", "EXIT", "QUIT"}


class LexError(Exception):
    """Protocol-level rejection carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(raw):
    """Return (command, args) or None for a blank line."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    if not CMD_RE.match(command) or command not in CMDS:
        raise LexError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_RE.match(key) or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def decode_int(args, key, default=None, required=False):
    """Decode a bounded decimal integer without float conversion."""
    if key not in args:
        if required:
            raise LexError("ARG")
        return default
    raw = args[key]
    if not INT_RE.match(raw):
        raise LexError("ARG")
    value = int(raw)
    if value < -2147483648 or value > 2147483647:
        raise LexError("ARG")
    return value


def decode_text(args, key, default=None, required=False):
    """Read a non-empty single-token text argument."""
    if key not in args:
        if required:
            raise LexError("ARG")
        return default
    value = args[key]
    if not value or value.startswith("-"):
        raise LexError("ARG")
    return value


def ensure_args(args, allowed):
    """Reject unknown or misplaced keys."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
