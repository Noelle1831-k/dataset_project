import re

COMMANDS = {"DEFINE", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "RANK", "REPORT", "EXIT", "QUIT"}
KINDS = {"unit", "integration", "edge", "stress"}
_ID_RE = re.compile(r"[A-Za-z0-9_-]{1,16}\Z")
_KEY_RE = re.compile(r"[a-z_]{1,12}\Z")


class LexError(Exception):
    """A line-level syntax problem."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a line into a command and ordered key/value pairs."""
    parts = line.split()
    if not parts:
        return None
    command = parts[0]
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not _KEY_RE.match(key) or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_int(raw, low, high):
    """Strict decimal parser with an inclusive range."""
    if not raw.isdigit() or len(raw) > 12:
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def parse_id(raw):
    if not _ID_RE.match(raw):
        raise LexError("ARG")
    return raw


def require_fields(fields, required):
    if set(fields) != set(required):
        raise LexError("SYNTAX")
    return fields


def require_subset(fields, allowed):
    if not set(fields) <= set(allowed):
        raise LexError("SYNTAX")
    return fields


def pick(fields, key, default=None):
    if key not in fields:
        if default is None:
            raise LexError("SYNTAX")
        return default
    return fields[key]
