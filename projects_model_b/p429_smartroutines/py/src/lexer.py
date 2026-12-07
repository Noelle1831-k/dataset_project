"""Line tokenizer plus typed decoders for the SmartRoutines line protocol."""

import re

MAX_ID_LEN = 16
ID_PATTERN = re.compile(r"[a-z0-9_]+")
GOALS = ("strength", "cardio", "mobility")
EQUIPS = ("none", "bands", "dumbbell", "bike")
MUSCLES = ("legs", "core", "arms", "back", "cardio")
MAX_SCORE = 1000


def tokenize(line):
    """Split one raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Decode an optionally signed decimal token as (value, ok)."""
    body = text[1:] if text[:1] in ("+", "-") else text
    if not body or not body.isdigit():
        return 0, False
    if len(body) > 9:
        return 0, False
    return int(text), True


def parse_id(text):
    """Normalise an identifier token, returning None when malformed."""
    if not text or len(text) > MAX_ID_LEN:
        return None
    low = text.lower()
    if ID_PATTERN.fullmatch(low) is None:
        return None
    return low


def parse_enum(text, allowed):
    """Case-fold an enum token and confirm membership."""
    low = text.lower()
    return low if low in allowed else None


def parse_name(text):
    """Exercise display names stay printable and single-token."""
    if not text or len(text) > 24:
        return None
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return None
    return text


def has_arity(tokens, exact):
    """True when the token list has exactly the required arity."""
    return len(tokens) == exact


def in_range(value, low, high):
    """Inclusive integer bounds test used by every builder."""
    return low <= value <= high
