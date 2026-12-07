"""Tokenizer and strict typed-value decoders for the league protocol."""

import re

MAX_ABS = 1000000000
INT_RE = re.compile(r"^-?[0-9]+$")
IDENT_RE = re.compile(r"^[A-Za-z0-9_-]+$")
KEY_RE = re.compile(r"^[a-z_]+$")


class LexFailure(Exception):
    """A protocol validation failure carrying a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def fail(code, detail=""):
    """Raise a protocol failure with a short, stable code."""
    raise LexFailure(code, detail)


def tokenize(line):
    """Split a physical input line into whitespace-delimited tokens."""
    tokens = line.strip().split()
    if not tokens:
        fail("SYNTAX", "empty command")
    if len(tokens) > 10:
        fail("SYNTAX", "too many tokens")
    return tokens


def is_ident(value):
    """Return True for a non-empty safe identifier token."""
    return bool(value) and IDENT_RE.match(value) is not None


def parse_command(line):
    """Decode the command word and its unique key=value arguments."""
    tokens = tokenize(line)
    command = tokens[0]
    if not command.isalpha() or command != command.upper():
        fail("SYNTAX", "command word")
    params = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            fail("SYNTAX", "argument shape")
        key, value = token.split("=")
        if not key or key != key.lower():
            fail("SYNTAX", "argument key")
        if KEY_RE.match(key) is None:
            fail("SYNTAX", "argument key")
        if not value:
            fail("SYNTAX", "argument value")
        if key in params:
            fail("SYNTAX", "duplicate argument")
        params[key] = value
    return command, params


def ensure_keys(params, required, optional=()):
    """Check that all required keys exist and no unknown keys appear."""
    allowed = set(required) | set(optional)
    for key in required:
        if key not in params:
            fail("ARG", "missing " + key)
    for key in params:
        if key not in allowed:
            fail("SYNTAX", "unknown " + key)


def require_int(params, key, low, high):
    """Decode one bounded integer argument or raise a typed failure."""
    if key not in params:
        fail("ARG", "missing " + key)
    raw = params[key]
    if INT_RE.match(raw) is None:
        fail("ARG", "not an integer")
    if len(raw.lstrip("-")) > 12:
        fail("BOUNDS", "integer width")
    value = int(raw, 10)
    if value < low or value > high:
        fail("BOUNDS", "integer range")
    return value


def require_ident(params, key, max_len):
    """Decode one identifier argument with a length bound."""
    if key not in params:
        fail("ARG", "missing " + key)
    value = params[key]
    if not is_ident(value):
        fail("ARG", "identifier characters")
    if len(value) > max_len:
        fail("BOUNDS", "identifier length")
    return value
