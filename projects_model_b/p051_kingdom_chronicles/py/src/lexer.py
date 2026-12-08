"""Line tokenizer, typed decoders and syntax validators for the CLI."""
import re

_SPLIT = re.compile(r"[ \t]+")
_ID = re.compile(r"^[A-Za-z0-9_]{1,15}$")
_HOUSE = re.compile(r"^[A-Za-z0-9_]{1,12}$")


class LexError(Exception):
    """Raised when a line cannot be decoded into a typed command."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split a raw stdin line into command word and argument tokens."""
    text = line.strip()
    if not text:
        return []
    return [part for part in _SPLIT.split(text) if part]


def is_command_word(token):
    """A command word is a bare alphabetic token (never a key=value pair)."""
    return token.isalpha()


def split_pairs(tokens):
    """Convert `key=value` tokens into ordered pairs, rejecting malformed ones."""
    pairs = []
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key or not value:
            raise LexError("SYNTAX")
        pairs.append((key, value))
    return pairs


def pair_map(pairs):
    """Build a keyword map while rejecting repeated keys."""
    mapping = {}
    for key, value in pairs:
        if key in mapping:
            raise LexError("SYNTAX")
        mapping[key] = value
    return mapping


def require_keys(mapping, required, allowed):
    """Validate unknown/missing keywords for a single command."""
    for key in mapping:
        if key not in allowed:
            raise LexError("SYNTAX")
    for key in required:
        if key not in mapping:
            raise LexError("ARG")


def decode_int(text, low, high, code="RANGE"):
    """Strict decimal integer decoder with an explicit inclusive range."""
    body = text[1:] if text[:1] in ("-", "+") else text
    if not body or not body.isdigit():
        raise LexError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise LexError(code)
    return value


def decode_id(text):
    """Kingdom ids are case-folded to lowercase for stable identity."""
    if not _ID.match(text):
        raise LexError("SYNTAX")
    return text.lower()


def decode_house(text):
    """House names keep their original casing but are length bounded."""
    if not _HOUSE.match(text):
        raise LexError("SYNTAX")
    return text


def decode_asset(text):
    """Asset keywords are matched case-insensitively against the domain table."""
    if not _ID.match(text):
        raise LexError("SYNTAX")
    return text.lower()
