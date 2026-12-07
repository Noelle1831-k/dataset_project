"""Line tokenizer and typed field decoders for the traffic CLI."""
import re

_ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,24}$")
_NODE_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
_INT_RE = re.compile(r"^-?[0-9]{1,12}$")

REQUIRED = object()


def split_fields(line):
    """Return (verb, pairs) or None when the line is structurally malformed."""
    words = line.split()
    if not words:
        return None
    verb = words[0].upper()
    pairs = {}
    for word in words[1:]:
        if "=" not in word:
            return None
        key, _, value = word.partition("=")
        if not key or key in pairs:
            return None
        pairs[key.lower()] = value
    return verb, pairs


def dec_int(pairs, key, low, high, default=REQUIRED):
    """Decode a bounded integer, raising ValueError carrying an ERR code."""
    if key not in pairs:
        if default is REQUIRED:
            raise ValueError("ERR ARG")
        return default
    raw = pairs[key]
    if not _INT_RE.match(raw):
        raise ValueError("ERR ARG")
    value = int(raw)
    if value < low or value > high:
        raise ValueError("ERR RANGE")
    return value


def dec_name(pairs, key, node=False):
    """Decode a segment id or node name with the matching character class."""
    if key not in pairs:
        raise ValueError("ERR ARG")
    raw = pairs[key]
    pattern = _NODE_RE if node else _ID_RE
    if not pattern.match(raw):
        raise ValueError("ERR ARG")
    return raw


def dec_enum(pairs, key, allowed, default=REQUIRED):
    """Decode an upper-case symbolic token against a fixed vocabulary."""
    if key not in pairs:
        if default is REQUIRED:
            raise ValueError("ERR ARG")
        return default
    value = pairs[key].upper()
    if value not in allowed:
        raise ValueError("ERR ARG")
    return value
