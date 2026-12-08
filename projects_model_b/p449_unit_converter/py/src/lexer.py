"""Strict tokenizer and scalar decoders for the unit-converter protocol."""
import re

NAME_RE = re.compile(r"^[A-Za-z0-9_.:-]{1,24}$")
MAX_INT = 1_000_000_000
MAX_QUANTITY = 5_000_000


class LexError(Exception):
    """A recoverable syntax or scalar validation failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-empty command line into whitespace tokens."""
    return line.strip().split()


def decode_name(text):
    """Decode and validate a protocol identifier or unit name."""
    if NAME_RE.fullmatch(text) is None:
        raise LexError("BAD_NAME")
    return text


def decode_int(text):
    """Decode a base-10 integer with an explicit sign and inclusive bounds."""
    if not text:
        raise LexError("BAD_INT")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise LexError("BAD_INT")
    value = int(text)
    if value < -MAX_INT or value > MAX_INT:
        raise LexError("BAD_INT")
    return value


def decode_quantity(text):
    """Decode a conversion input bounded for exact IEEE-754 parity."""
    value = decode_int(text)
    if value < -MAX_QUANTITY or value > MAX_QUANTITY:
        raise LexError("BAD_INT")
    return value


def parse_pairs(tokens, allowed):
    """Parse key=value tokens into a dictionary, rejecting duplicates."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("BAD_SYNTAX")
        key, value = token.split("=")
        if not key or not value or key not in allowed or key in pairs:
            raise LexError("BAD_SYNTAX")
        pairs[key] = value
    return pairs


def require_keys(pairs, required, optional=()):
    """Ensure required keys are present and no unexpected keys remain."""
    keys = set(pairs)
    if not set(required).issubset(keys) or keys - set(required) - set(optional):
        raise LexError("BAD_SYNTAX")
