"""Line tokenizer and primitive validation helpers."""
from dataclasses import dataclass

MAX_PARTS = 11
MAX_TOKEN = 64


@dataclass(frozen=True)
class Pair:
    key: str
    value: str


def split_line(line):
    """Return whitespace tokens, or None when the physical line is too wide."""
    text = line.strip()
    if not text:
        return []
    parts = text.split()
    if len(parts) > MAX_PARTS:
        return None
    for part in parts:
        if len(part) > MAX_TOKEN:
            return None
    return parts


def decode_pairs(parts):
    """Decode argument tokens into a unique key/value dictionary."""
    pairs = {}
    for part in parts:
        if "=" not in part:
            return None
        key, value = part.split("=", 1)
        if not key or not value or key in pairs:
            return None
        if not valid_ident(key, 16) or key.lower() != key:
            return None
        pairs[key] = value
    return pairs


def parse_int(text):
    """Parse a base-10 integer without accepting signs or whitespace."""
    if not text or not text.isdigit():
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def valid_ident(text, maximum):
    """Identifiers/titles use only portable ASCII word characters."""
    if not text or len(text) > maximum:
        return False
    for char in text:
        if not (char.isalnum() or char in "-_"):
            return False
    return True


def in_range(value, low, high):
    return value is not None and low <= value <= high


def missing(pairs, key):
    return key not in pairs or pairs[key] == ""
