"""Line tokenizer and typed argument decoders for the board CLI."""

import re

WORD_RE = re.compile(r"^[A-Za-z0-9_]+$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")


def tokenize(line):
    """Split one physical line into stripped whitespace tokens."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode key=value tokens into a dictionary, rejecting malformed keys."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or KEY_RE.match(key.lower()) is None:
            return None, "SYNTAX"
        key = key.lower()
        if key in pairs:
            return None, "SYNTAX"
        pairs[key] = value
    return pairs, None


def parse_int(text, low, high):
    """Parse a base-10 integer within inclusive bounds, returning None on error."""
    if text is None or text == "":
        return None
    body = text[1:] if text[:1] in ("+", "-") else text
    if not body or not body.isdigit():
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def parse_word(text, max_len=8):
    """Validate a compact alphanumeric identifier and normalize its case."""
    if text is None or len(text) > max_len or WORD_RE.match(text) is None:
        return None
    return text.upper()


def parse_team(text):
    """Validate a team token and return its canonical uppercase spelling."""
    if text is None:
        return None
    upper = text.upper()
    return upper if upper in ("RED", "BLUE") else None


def require_keys(pairs, required):
    """Return an error code when any mandatory key is absent."""
    for key in required:
        if key not in pairs:
            return "ARG"
    return None


def reject_keys(pairs, allowed):
    """Return an error code when extra keys are supplied."""
    for key in pairs:
        if key not in allowed:
            return "ARG"
    return None
