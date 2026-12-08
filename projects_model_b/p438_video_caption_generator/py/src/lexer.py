"""Tokenizer and strict scalar decoders for the caption protocol."""
from dataclasses import dataclass

MAX_TOKEN = 24


@dataclass
class Parsed:
    cmd: str
    pairs: dict
    error: str = ""


def normalize(line):
    """Collapse surrounding whitespace without accepting embedded tabs as syntax."""
    return " ".join(line.strip().split())


def parse_pairs(line):
    """Split a command line into unique key=value pairs."""
    text = normalize(line)
    if not text:
        return Parsed("", {}, "SYNTAX")
    parts = text.split(" ")
    cmd = parts[0]
    pairs = {}
    for item in parts[1:]:
        if "=" not in item:
            return Parsed(cmd, {}, "SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or key in pairs:
            return Parsed(cmd, {}, "SYNTAX")
        pairs[key] = value
    return Parsed(cmd, pairs)


def parse_int(value, lo, hi):
    """Decode a base-10 integer inside inclusive bounds."""
    body = value.lstrip("+-")
    if not body or not body.isdigit():
        return None, "ARG"
    number = int(value)
    if number < lo or number > hi:
        return None, "RANGE"
    return number, None


def valid_tag(value, limit=MAX_TOKEN):
    """Accept compact ascii identifiers used by video and language tags."""
    if not value or len(value) > limit:
        return False
    for ch in value:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def require(pairs, keys):
    """Return an argument error unless all keys are present."""
    for key in keys:
        if key not in pairs:
            return "ARG"
    return None


def only(pairs, allowed):
    """Reject unknown keys so misspellings cannot silently succeed."""
    for key in pairs:
        if key not in allowed:
            return "ARG"
    return None
