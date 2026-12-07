"""Line tokenizer and typed field decoders for the travel planner CLI."""
import re

TOKEN_MAX = 64
KEY_MAX = 16
ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,12}$")
CODE_RE = re.compile(r"^[A-Za-z][A-Za-z0-9]{0,6}$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]{0,15}$")
INT_RE = re.compile(r"^-?[0-9]{1,9}$")
MODES = ("car", "rail", "bus", "air")


class LexError(Exception):
    """Carries one canonical ERR code; never aborts the CLI loop."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    """Split a raw protocol line into space-separated tokens."""
    tokens = line.split()
    if not tokens:
        raise LexError("SYNTAX")
    if len(tokens) > 16:
        raise LexError("SYNTAX")
    for token in tokens:
        if len(token) > TOKEN_MAX:
            raise LexError("SYNTAX")
        if token != token.strip():
            raise LexError("SYNTAX")
    return tokens


def decode_kv(tokens):
    """Decode trailing `key=value` tokens into a dict, rejecting duplicates."""
    fields = {}
    for token in tokens:
        parts = token.split("=")
        if len(parts) != 2:
            raise LexError("SYNTAX")
        key, raw = parts[0], parts[1]
        if not KEY_RE.match(key) or not raw:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = raw
    return fields


def allow_only(fields, allowed):
    """Reject any field name outside the command's allow-list."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")


def parse_int(fields, key, low, high, default=None):
    """Decode a bounded integer field with explicit range diagnostics."""
    if key not in fields:
        if default is None:
            raise LexError("ARG")
        return default
    raw = fields[key]
    if not INT_RE.match(raw):
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def has_all(fields, keys):
    """Return True when every required field name is present."""
    for key in keys:
        if key not in fields:
            raise LexError("ARG")
    return True


def parse_id(fields, key):
    """Decode a bounded identifier token."""
    if key not in fields:
        raise LexError("ARG")
    raw = fields[key]
    if not ID_RE.match(raw):
        raise LexError("RANGE")
    return raw


def parse_code(fields, key):
    """Decode a 1..7 character station code."""
    if key not in fields:
        raise LexError("ARG")
    raw = fields[key]
    if not CODE_RE.match(raw):
        raise LexError("RANGE")
    return raw


def parse_mode(fields, key, default=None):
    """Decode one of the four canonical transport modes, or a fallback."""
    if key not in fields:
        return default
    raw = fields[key]
    if raw not in MODES:
        raise LexError("RANGE")
    return raw


def parse_optional_text(fields, key):
    """Decode a free-form station code when present, else None."""
    if key not in fields:
        return None
    return parse_code(fields, key)
