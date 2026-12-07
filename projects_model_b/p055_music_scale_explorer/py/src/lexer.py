"""Line tokenizer and strict scalar decoders for the scale CLI."""

import re

_ID_RE = re.compile(r"[A-Za-z][A-Za-z0-9_-]{0,23}\Z")
_NAME_RE = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,23}\Z")


class ParseError(Exception):
    """Carries a stable ERR code across module boundaries."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line on arbitrary spaces and tabs."""
    return line.strip().split()


def _is_int_text(raw):
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    return bool(body) and body.isdigit()


def decode_int(raw, low, high):
    """Decode a bounded base-10 integer with exact sign handling."""
    if not _is_int_text(raw):
        raise ParseError("ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def decode_id(raw):
    """Accept a compact, shell-friendly identifier."""
    if not _ID_RE.fullmatch(raw):
        raise ParseError("ARG")
    return raw


def decode_name(raw):
    """Accept a canonical display token without whitespace."""
    if not _NAME_RE.fullmatch(raw):
        raise ParseError("ARG")
    return raw


def decode_pattern(raw):
    """Decode comma-separated positive semitone steps."""
    parts = raw.split(",")
    if len(parts) < 3 or len(parts) > 12:
        raise ParseError("RANGE")
    steps = []
    for part in parts:
        if not part or not part.isdigit():
            raise ParseError("ARG")
        value = int(part, 10)
        if value < 1 or value > 12:
            raise ParseError("RANGE")
        steps.append(value)
    if sum(steps) > 48:
        raise ParseError("RANGE")
    return steps


def decode_enum(raw, allowed):
    """Validate a lower-case enumerated token."""
    if raw not in allowed:
        raise ParseError("ARG")
    return raw


def decode_flag(raw):
    """Decode the explicit 0/1 boolean representation."""
    return decode_int(raw, 0, 1)


def decode_fields(tokens, allowed):
    """Parse unique key=value fields, rejecting every unknown shape."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ParseError("ARG")
        key, value = token.split("=", 1)
        if not key or not value or key not in allowed:
            raise ParseError("ARG")
        if key in fields:
            raise ParseError("ARG")
        fields[key] = value
    return fields
