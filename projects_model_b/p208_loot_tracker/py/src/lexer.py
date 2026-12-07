"""Line tokenizer and typed value decoders for the loot tracker protocol."""

MAX_KEY_LEN = 16
MAX_VALUE_LEN = 24
NAME_CHARS = frozenset(
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-"
)
DIGITS = frozenset("0123456789")
MAX_INT_DIGITS = 9
LOWER = frozenset("abcdefghijklmnopqrstuvwxyz")
KEY_CHARS = frozenset("abcdefghijklmnopqrstuvwxyz_")


class LexError(Exception):
    """Carries one protocol error code out of a decoding helper."""


def tokenize(line):
    """Split one raw line into whitespace separated tokens, or None when blank."""
    text = line.strip()
    if not text:
        return None
    return text.split()


def parse_pairs(tokens):
    """Decode `key=value` tokens into a dict; raises LexError on any malformed shape."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, raw = token.split("=")
        if not key or len(key) > MAX_KEY_LEN:
            raise LexError("SYNTAX")
        if key[0] not in LOWER:
            raise LexError("SYNTAX")
        for ch in key:
            if ch not in KEY_CHARS:
                raise LexError("SYNTAX")
        if not raw or len(raw) > MAX_VALUE_LEN:
            raise LexError("SYNTAX")
        for ch in raw:
            if ch not in NAME_CHARS:
                raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("BAD_ARG")
        pairs[key] = raw
    return pairs


def decode_int(raw, low, high):
    """Parse an optional-sign ASCII integer and enforce an inclusive range."""
    body = raw
    negative = False
    if body and body[0] in "+-":
        negative = body[0] == "-"
        body = body[1:]
    if not body or len(body) > MAX_INT_DIGITS:
        raise LexError("BAD_ARG")
    for ch in body:
        if ch not in DIGITS:
            raise LexError("BAD_ARG")
    value = int(body)
    if negative:
        value = -value
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def decode_id(raw):
    """Validate an entity identifier (1..24 name characters)."""
    if not raw or len(raw) > MAX_VALUE_LEN:
        raise LexError("BAD_ARG")
    for ch in raw:
        if ch not in NAME_CHARS:
            raise LexError("BAD_ARG")
    return raw


def decode_enum(raw, allowed):
    """Match a value against a fixed upper-case vocabulary."""
    if raw not in allowed:
        raise LexError("BAD_ARG")
    return raw


def require_keys(pairs, required):
    """Ensure every required key is present, returning the pair dict."""
    for key in required:
        if key not in pairs:
            raise LexError("SYNTAX")
    return pairs
