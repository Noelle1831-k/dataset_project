"""Line tokenizer and strict typed decoders shared by the catalog engine."""
import re


class LexError(Exception):
    """Syntax or argument error carrying a stable protocol code."""

    def __init__(self, code, message):
        super().__init__(message)
        self.code = code


_WORD = re.compile(r"^[A-Za-z0-9_-]+$")
_INT = re.compile(r"^[+-]?[0-9]+$")


def tokenize(line):
    """Split one input line into whitespace-free tokens."""
    return [part for part in line.strip().split() if part]


def parse_word(text, maximum=24):
    """Validate a compact identifier/name token and return it unchanged."""
    if text is None or len(text) > maximum or not _WORD.match(text):
        raise LexError("SYNTAX", "bad word token")
    return text


def parse_int(text, low, high):
    """Decode a base-10 integer in an inclusive range."""
    if text is None or not _INT.match(text):
        raise LexError("ARG", "bad integer")
    try:
        value = int(text, 10)
    except ValueError as exc:
        raise LexError("ARG", "integer overflow") from exc
    if value < low or value > high:
        raise LexError("ARG", "integer out of bounds")
    return value


def parse_enum(text, allowed):
    """Decode a lowercase option from a fixed allowed set."""
    if text is None:
        raise LexError("ARG", "missing option")
    value = text.lower()
    if value not in allowed:
        raise LexError("ARG", "unsupported option")
    return value


def parse_option(token, allowed):
    """Parse a key=value option, rejecting duplicates later in callers."""
    if "=" not in token:
        raise LexError("SYNTAX", "expected key=value")
    key, value = token.split("=", 1)
    if not key or not value or key.lower() not in allowed:
        raise LexError("SYNTAX", "unknown option")
    return key.lower(), value
