"""Protocol token parsing shared by the review engine."""

import re

from models import ID_CEILING

WORD_RE = re.compile(r"[^\x20\x09\x0b\x0c\x0d]+")


def words(raw):
    """Python str.split() with no argument: every whitespace run separates words."""
    return WORD_RE.findall(raw)


def split_head(rest):
    """Split '<id> <text...>' keeping the text verbatim."""
    if not rest:
        return None
    return rest.split(None, 1)


def parse_count(raw):
    """Strict decimal count: -1 when raw is not one all-digit word."""
    parts = words(raw)
    if len(parts) != 1:
        return -1
    token = parts[0]
    value = 0
    for ch in token:
        if ch < "0" or ch > "9":
            return -1
        value = value * 10 + (ord(ch) - 48)
        if value > ID_CEILING:
            return ID_CEILING
    return value
