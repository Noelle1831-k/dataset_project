"""Lexical decoding and strict argument validation for the mission CLI."""
import re
from dataclasses import dataclass

_KEY_RE = re.compile(r"[a-z_]+")
_INT_RE = re.compile(r"[0-9]+")
_TOKEN_RE = re.compile(r"[A-Za-z0-9_-]{1,24}")


class LexError(Exception):
    """Carries a protocol-level error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Command:
    """A verb plus its ordered key/value argument map."""

    verb: str
    args: dict


def parse_line(line):
    """Return a Command, or None for a blank line."""
    raw = line.strip()
    if not raw:
        return None
    parts = raw.split()
    verb = parts[0].upper()
    args = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, value = item.split("=", 1)
        key = key.lower()
        if not _KEY_RE.fullmatch(key) or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return Command(verb, args)


def require_keys(args, allowed, required):
    """Validate membership, duplicates and mandatory keys."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
    for key in required:
        if key not in args:
            raise LexError("SYNTAX")


def read_int(args, key, low, high, required=True):
    """Decode one bounded non-negative integer."""
    if key not in args:
        if required:
            raise LexError("SYNTAX")
        return None
    raw = args[key]
    if not _INT_RE.fullmatch(raw):
        raise LexError("BAD_ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def read_token(args, key, required=True, upper=False, lower=False):
    """Decode a bounded identifier-like string token."""
    if key not in args:
        if required:
            raise LexError("SYNTAX")
        return None
    raw = args[key]
    if not _TOKEN_RE.fullmatch(raw):
        raise LexError("BAD_ARG")
    if upper:
        return raw.upper()
    if lower:
        return raw.lower()
    return raw


def read_choice(args, key, choices, required=True):
    """Decode a token constrained to a known vocabulary."""
    value = read_token(args, key, required=required, lower=True)
    if value is None:
        return None
    if value not in choices:
        raise LexError("BAD_ARG")
    return value


def split_optional(args, names):
    """Read integer bounds that may be absent and preserve None."""
    return {name: read_int(args, name, 0, 2000000000, required=False) for name in names}
