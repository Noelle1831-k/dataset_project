"""Tokenization, key=value decoding, and strict scalar validation."""
class InputError(Exception):
    """Raised when a protocol line cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line into clean whitespace tokens."""
    return [part for part in line.strip().split() if part]


def decode_fields(tokens):
    """Decode the leading command plus unique key=value fields."""
    if not tokens:
        raise InputError("SYNTAX")
    command = tokens[0].upper()
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise InputError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise InputError("SYNTAX")
        fields[key.lower()] = value
    return command, fields


def decode_int(value, low, high):
    """Decode a bounded decimal integer without accepting signs or spaces."""
    if value is None or not value.isdigit():
        raise InputError("ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise InputError("BOUNDS")
    return number


def require_all(fields, names):
    """Require every named field and reject unknown keys."""
    allowed = set(names)
    if set(fields) - allowed or allowed - set(fields):
        raise InputError("ARG")
    return [fields[name] for name in names]


def optional_fields(fields, names):
    """Validate an optional field set, returning the original mapping."""
    if set(fields) - set(names):
        raise InputError("ARG")
    return fields
