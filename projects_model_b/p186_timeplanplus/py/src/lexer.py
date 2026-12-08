"""Token decoding and shared scalar validation for TimePlanPlus."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
TITLE_RE = re.compile(r"^[A-Za-z0-9_.-]{1,24}$")


def tokenize(line):
    """Split a key=value word sequence, rejecting malformed or duplicate keys."""
    words = line.split()
    pairs = {}
    for word in words:
        if word.count("=") != 1:
            return None
        key, value = word.split("=")
        if not key or not value or key in pairs:
            return None
        pairs[key] = value
    return pairs


def to_int(raw, low, high):
    """Decode a canonical decimal integer inside an inclusive range."""
    if raw is None or not raw or not raw.isdigit():
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def valid_id(raw):
    """Validate a task or habit identifier."""
    return raw is not None and ID_RE.match(raw) is not None


def valid_title(raw):
    """Validate a compact title token."""
    return raw is not None and TITLE_RE.match(raw) is not None


def has_keys(pairs, required, allowed):
    """Check required keys, reject extras and report a syntax failure."""
    if pairs is None or not set(required).issubset(pairs):
        return False
    return set(pairs).issubset(set(allowed))
