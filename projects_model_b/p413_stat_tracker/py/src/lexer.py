"""Strict line tokenizer and typed argument decoders."""

import re
from domain import ID_MAX, NAME_MAX, STAT_MAX, is_valid_role, is_valid_sport

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,%d}$" % ID_MAX)
NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,%d}$" % NAME_MAX)
INT_RE = re.compile(r"^[0-9]+$")


class ParseError(Exception):
    """Raised with a stable ERR code when input cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one command line into an uppercase verb and lowercase key map."""
    parts = line.strip().split()
    if not parts:
        return "", {}
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise ParseError("BAD_ARG")
        key, value = token.split("=", 1)
        if not key or not value or key != key.lower() or key in args:
            raise ParseError("BAD_ARG")
        args[key] = value
    return command, args


def parse_uint(raw, limit=STAT_MAX):
    """Decode a non-negative decimal integer without sign or float syntax."""
    if not raw or not INT_RE.match(raw):
        raise ParseError("BAD_ARG")
    value = int(raw)
    if value > limit:
        raise ParseError("BAD_ARG")
    return value


def validate_id(raw):
    """Validate and return a player identifier."""
    if not raw or not ID_RE.match(raw):
        raise ParseError("BAD_ARG")
    return raw


def validate_name(raw):
    """Validate and return a display name token."""
    if not raw or not NAME_RE.match(raw):
        raise ParseError("BAD_ARG")
    return raw


def validate_sport(raw):
    """Validate and return a sport token."""
    if not raw or not is_valid_sport(raw):
        raise ParseError("BAD_ARG")
    return raw


def validate_role(raw):
    """Validate and return a role token."""
    if not raw or not is_valid_role(raw):
        raise ParseError("BAD_ARG")
    return raw


def check_keys(args, allowed):
    """Reject any argument outside an operation's explicit schema."""
    for key in args:
        if key not in allowed:
            raise ParseError("BAD_ARG")
