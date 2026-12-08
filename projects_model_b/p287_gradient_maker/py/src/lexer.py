"""Line tokenizer and typed field decoders for the gradient CLI."""
import re

ID_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,11}$")
HEX_RE = re.compile(r"^[0-9A-Fa-f]{6}$")
DIGITS_RE = re.compile(r"^[0-9]+$")


class LexError(Exception):
    """Syntax or bounds failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split a raw input line into an upper-case keyword and raw tokens."""
    parts = line.strip().split()
    if not parts:
        return "", []
    return parts[0].upper(), parts[1:]


def parse_fields(raw_tokens, allowed):
    """Decode key=value tokens, rejecting unknown or duplicated keys."""
    fields = {}
    for token in raw_tokens:
        if "=" not in token:
            raise LexError("BAD_ARG")
        key, _, value = token.partition("=")
        key = key.lower()
        if not key or key not in allowed:
            raise LexError("BAD_KEY")
        if key in fields:
            raise LexError("BAD_ARG")
        fields[key] = value
    return fields


def require(fields, names):
    """Guard that every required key is present."""
    for name in names:
        if name not in fields:
            raise LexError("BAD_ARG")


def parse_int(fields, key, low, high):
    """Decode a bounded non-negative base-10 integer field."""
    raw = fields[key]
    if not DIGITS_RE.match(raw):
        raise LexError("BAD_ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("BAD_RANGE")
    return value


def parse_id(fields, key="id"):
    """Decode a gradient identifier."""
    raw = fields[key]
    if not ID_RE.match(raw):
        raise LexError("BAD_ID")
    return raw


def parse_color(fields, key="color"):
    """Decode a six digit hexadecimal colour into channel triplets."""
    raw = fields[key]
    if not HEX_RE.match(raw):
        raise LexError("BAD_COLOR")
    return (int(raw[0:2], 16), int(raw[2:4], 16), int(raw[4:6], 16))


def parse_type(fields, key="type"):
    """Decode a gradient family keyword."""
    raw = fields[key].lower()
    if raw not in ("linear", "radial"):
        raise LexError("BAD_TYPE")
    return raw
