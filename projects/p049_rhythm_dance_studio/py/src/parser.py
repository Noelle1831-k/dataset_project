"""Line tokenizer and strict scalar validation helpers."""
import re

_ID_RE = re.compile(r"[A-Za-z0-9_]+$")
_INT_RE = re.compile(r"-?\d+$")


def tokenize(line):
    """Split a protocol line into whitespace-delimited fields."""
    return line.strip().split()


def parse_int(token, low, high):
    """Return a bounded integer, or None when the token is malformed."""
    if token is None or _INT_RE.fullmatch(token) is None:
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    """Identifiers are short ASCII alphanumeric words."""
    if token is None:
        return False
    size = len(token)
    if size < 1 or size > 15:
        return False
    return _ID_RE.fullmatch(token) is not None


def valid_text(token, limit):
    """Display names and titles are compact non-empty words."""
    if token is None:
        return False
    size = len(token)
    if size < 1 or size > limit:
        return False
    return not any(ch.isspace() for ch in token)


def clamp(value, low, high):
    """Bound an integer without floating-point arithmetic."""
    if value < low:
        return low
    if value > high:
        return high
    return value
