"""Strict tokenization and integer decoding for the comparator protocol."""
import re

MAX_ID_LEN = 24
INT_RE = re.compile(r"-?[0-9]+")
UINT_RE = re.compile(r"[0-9]+")


class DecodeError(ValueError):
    """A protocol error carrying the exact ERR code to print."""

    def __init__(self, code="ARGS"):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line on any ASCII whitespace."""
    return line.split()


def valid_id(text):
    """Return True for the compact identifier alphabet."""
    if not 1 <= len(text) <= MAX_ID_LEN:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_int(text, low, high):
    """Decode a signed cell and enforce its inclusive bounds."""
    if INT_RE.fullmatch(text) is None:
        raise DecodeError("VALUE")
    value = int(text)
    if value < low or value > high:
        raise DecodeError("RANGE")
    return value


def parse_uint(text, low, high):
    """Decode a non-negative count or index."""
    if UINT_RE.fullmatch(text) is None:
        raise DecodeError("RANGE")
    value = int(text)
    if value < low or value > high:
        raise DecodeError("RANGE")
    return value


def decode_columns(token, ncols):
    """Decode a comma-separated row payload against the dataset width."""
    parts = token.split(",")
    if len(parts) != ncols:
        raise DecodeError("SHAPE")
    return [parse_int(part, -1000000000, 1000000000) for part in parts]


def parse_command(text):
    """Normalize the command word while preserving identifier case."""
    return text.upper()
