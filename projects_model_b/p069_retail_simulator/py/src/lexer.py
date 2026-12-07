"""Token decoding and argument validation for the retail command loop."""

import re

SKU_RE = re.compile(r"^[A-Z0-9_]{1,12}$")
DIGITS_RE = re.compile(r"^[+]?[0-9]+$")


class LexError(Exception):
    """A syntax or range failure with a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split a physical input line on ASCII whitespace."""
    return [part for part in line.strip().split() if part]


def decode_nonnegative(text):
    """Decode an integer made only from decimal digits."""
    if not DIGITS_RE.match(text):
        raise LexError("ERR ARG")
    value = int(text)
    if value > 10**18:
        raise LexError("ERR ARG")
    return value


def decode_sku(text):
    """Validate and return the canonical uppercase product key."""
    if not SKU_RE.match(text):
        raise LexError("ERR ARG")
    return text


def parse_fields(tokens):
    """Parse `key=value` fields, rejecting duplicates and bare tokens."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("ERR SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in fields:
            raise LexError("ERR SYNTAX")
        fields[key] = value
    return fields


def parse_command(line):
    """Return the upper-case verb and decoded key/value field mapping."""
    tokens = split_tokens(line)
    if not tokens:
        return None, {}
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise LexError("ERR SYNTAX")
        return command, {}
    fields = parse_fields(tokens[1:])
    return command, fields


def require_keys(fields, required):
    """Verify that no fields are missing and no unapproved fields are present."""
    allowed = set(required)
    for key in fields:
        if key not in allowed:
            raise LexError("ERR SYNTAX")
    for key in required:
        if key not in fields:
            raise LexError("ERR SYNTAX")
