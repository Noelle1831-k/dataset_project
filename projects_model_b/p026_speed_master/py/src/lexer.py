"""Strict tokenizer and scalar decoders for the Speed Master line protocol."""
import re

ID_PATTERN = re.compile(r"[A-Za-z0-9_-]{1,16}")
DIGITS = "0123456789"


class TokenError(Exception):
    """Carries a protocol error code when a raw line cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_pairs(line):
    """Decode a raw line into an upper-case command and its key/value map."""
    tokens = line.split()
    if not tokens:
        raise TokenError("BAD_SYNTAX")
    command = tokens[0].upper()
    pairs = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise TokenError("BAD_SYNTAX")
        key, _, raw = token.partition("=")
        if not key or not raw:
            raise TokenError("BAD_SYNTAX")
        key = key.lower()
        if key in pairs:
            raise TokenError("BAD_ARG")
        pairs[key] = raw
    return command, pairs


def parse_int(raw):
    """Decode a strict non-negative decimal integer, rejecting signs and junk."""
    if not raw:
        raise TokenError("BAD_TYPE")
    for char in raw:
        if char not in DIGITS:
            raise TokenError("BAD_TYPE")
    if len(raw) > 9:
        raise TokenError("RANGE")
    return int(raw)


def parse_id(raw):
    """Validate a short identifier used for cars and tracks."""
    if ID_PATTERN.fullmatch(raw) is None:
        raise TokenError("BAD_ARG")
    return raw


def require(pairs, keys):
    """Require the argument map to contain exactly the expected keys."""
    expected = set(keys)
    if set(pairs.keys()) != expected:
        raise TokenError("BAD_ARG")
    return [pairs[key] for key in keys]


def bounded(value, low, high):
    """Ensure an integer stays inside the inclusive domain window."""
    if value < low or value > high:
        raise TokenError("RANGE")
    return value
