"""Line tokenization and strict primitive decoders for the visualizer protocol."""
import re

_SIGNED_INT = re.compile(r"[+-]?[0-9]+")
_INT_LIMIT = 9223372036854775807


class LexError(Exception):
    """A protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(raw):
    """Split a raw line into whitespace-separated protocol tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    """Decode a bounded signed decimal integer, or return None."""
    if not isinstance(token, str) or not _SIGNED_INT.fullmatch(token):
        return None
    try:
        value = int(token, 10)
    except ValueError:
        return None
    if value < -_INT_LIMIT - 1 or value > _INT_LIMIT:
        return None
    return value


def parse_pairs(tokens, allowed):
    """Parse key=value tokens into a dictionary while rejecting duplicates."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX")
        key = key.lower()
        if key not in allowed:
            raise LexError("KEY")
        if key in pairs:
            raise LexError("KEY")
        pairs[key] = value
    return pairs


def parse_range(token, lower, upper):
    """Parse an inclusive integer range and return None when it is invalid."""
    value = parse_int(token)
    if value is None or value < lower or value > upper:
        return None
    return value
