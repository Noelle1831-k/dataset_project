"""Line tokenizer and typed token decoders for the budget protocol."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,24}$")
CAT_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
MAX_LIMIT = 1000000000
MAX_AMOUNT = 1000000000
MAX_USAGE = 1000000


class LexError(Exception):
    """A recoverable protocol error carrying a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-empty line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_uint(text, maximum):
    """Decode a decimal unsigned integer, rejecting signs and overflow."""
    if not text or not text.isdigit():
        raise LexError("ARG")
    value = int(text, 10)
    if value > maximum:
        raise LexError("ARG")
    return value


def parse_id(text):
    """Validate and return an entity identifier."""
    if not ID_RE.match(text):
        raise LexError("ARG")
    return text


def parse_category(text):
    """Validate and return a category label."""
    if not CAT_RE.match(text):
        raise LexError("ARG")
    return text


def parse_args(tokens, allowed):
    """Decode key=value tokens into a dictionary, rejecting unknowns/dupes."""
    values = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or key not in allowed or key in values:
            raise LexError("SYNTAX")
        values[key] = value
    return values


def require(values, keys):
    """Require every named key and return a marker-free argument map."""
    for key in keys:
        if key not in values:
            raise LexError("ARG")
    return values
