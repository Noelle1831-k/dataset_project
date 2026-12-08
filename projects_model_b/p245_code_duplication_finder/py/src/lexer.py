"""Line tokenizer and typed argument decoders for the duplication CLI."""

import re

_NAME_RE = re.compile(r"^[a-z0-9][a-z0-9_.-]{0,31}$")
_TOKEN_RE = re.compile(r"^[a-z0-9_]{1,16}$")
_MAX_INT_TEXT = 12


class Fault(Exception):
    """Transport a canonical ERR code back to the command router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one protocol line on ASCII whitespace."""
    return line.strip().split()


def read_pairs(args, allowed, required):
    """Decode ordered key=value arguments, rejecting bad keys."""
    fields = {}
    for arg in args:
        if "=" not in arg:
            raise Fault("ERR SYNTAX")
        key, _, value = arg.partition("=")
        if key not in allowed or key in fields:
            raise Fault("ERR SYNTAX")
        fields[key] = value
    for key in required:
        if key not in fields:
            raise Fault("ERR SYNTAX")
    return fields


def parse_int(raw, low, high):
    """Parse a bounded decimal integer with explicit sign handling."""
    if not raw or len(raw) > _MAX_INT_TEXT:
        raise Fault("ERR ARG")
    body = raw[1:] if raw[0] == "-" else raw
    if not body.isdigit():
        raise Fault("ERR ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise Fault("ERR RANGE")
    return value


def parse_name(raw):
    """Validate a registered file key."""
    if not _NAME_RE.match(raw):
        raise Fault("ERR ARG")
    return raw


def parse_tokens(raw, max_count):
    """Decode a comma separated token stream into validated words."""
    if not raw:
        raise Fault("ERR RANGE")
    parts = raw.split(",")
    if len(parts) > max_count:
        raise Fault("ERR RANGE")
    for part in parts:
        if not _TOKEN_RE.match(part):
            raise Fault("ERR ARG")
    return parts


def parse_optional(fields, key, default, low, high):
    """Read an optional integer field or fall back to its default."""
    if key not in fields:
        return default
    return parse_int(fields[key], low, high)
