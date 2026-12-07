"""Line tokenizer and strict scalar decoders for the encyclopedia."""

ELEMENTS = ("fire", "water", "earth", "air", "dark", "light")
SORTS = ("id", "name", "hp", "atk", "def", "reward", "tier", "defeated")


class LexError(Exception):
    """Raised when a token or integer cannot be decoded."""


def decode_int(text):
    """Decode one non-negative decimal integer without signs or whitespace."""
    if not text or not text.isdigit():
        raise LexError("bad integer")
    value = int(text, 10)
    if value > 999999:
        raise LexError("integer range")
    return value


def tokenize(line):
    """Split a raw command line into non-empty whitespace tokens."""
    return line.strip().split()


def key_values(tokens, start=1):
    """Collect unique key=value arguments following the command verb."""
    pairs = {}
    for token in tokens[start:]:
        if "=" not in token:
            raise LexError("missing equals")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("bad pair")
        pairs[key] = value
    return pairs


def require(pairs, keys):
    """Return values for all required keys or reject the request."""
    values = []
    for key in keys:
        if key not in pairs:
            raise LexError("missing " + key)
        values.append(pairs[key])
    return values


def bounded(value, low, high):
    """Validate an inclusive integer range."""
    if value < low or value > high:
        raise LexError("out of range")
    return value
