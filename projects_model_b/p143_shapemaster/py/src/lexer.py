"""Tokenizers and strict primitive decoders for ShapeMaster lines."""
import re

_ID_RE = re.compile(r"^[A-Za-z0-9_]{1,12}$")
_INT_RE = re.compile(r"^-?\d+$")


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return an uppercased command and raw key=value parts."""
    tokens = line.strip().split()
    if not tokens:
        raise LexError("SYNTAX")
    return tokens[0].upper(), tokens[1:]


def decode_pairs(parts):
    """Decode unique lower-case keys without accepting positional junk."""
    result = {}
    for part in parts:
        if part.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in result:
            raise LexError("SYNTAX")
        result[key] = value
    return result


def ensure_keys(pairs, allowed):
    """Reject options outside a command's declared vocabulary."""
    for key in pairs:
        if key not in allowed:
            raise LexError("BAD_ARG")


def read_int(pairs, name, required=False, default=None, low=None, high=None):
    """Read a bounded base-10 integer with a canonical spelling."""
    if name not in pairs:
        if required:
            raise LexError("BAD_ARG")
        return default
    raw = pairs[name]
    if not _INT_RE.fullmatch(raw):
        raise LexError("BAD_ARG")
    try:
        value = int(raw, 10)
    except ValueError:
        raise LexError("BAD_ARG")
    if low is not None and value < low:
        raise LexError("RANGE")
    if high is not None and value > high:
        raise LexError("RANGE")
    return value


def read_enum(pairs, name, choices, required=False, default=None):
    """Read one token from a fixed symbolic vocabulary."""
    if name not in pairs:
        if required:
            raise LexError("BAD_ARG")
        return default
    value = pairs[name]
    if value not in choices:
        raise LexError("BAD_ARG")
    return value


def read_id(pairs, name="id"):
    """Read and validate an entity identifier."""
    if name not in pairs:
        raise LexError("BAD_ARG")
    value = pairs[name]
    if not _ID_RE.fullmatch(value):
        raise LexError("BAD_ARG")
    return value
