"""Strict token decoding for the line-oriented style audit protocol."""

MAX_COUNT = 1_000_000
MAX_PATH = 120
LANGS = ("PY", "JS", "CPP", "C")


def tokenize(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def decode_int(token, low=0, high=MAX_COUNT):
    """Decode a decimal integer and enforce inclusive bounds."""
    if not token:
        return None, "BAD_INT"
    body = token[1:] if token[0] == "-" else token
    if not body or not body.isdigit():
        return None, "BAD_INT"
    try:
        value = int(token)
    except ValueError:
        return None, "BAD_INT"
    if value < low or value > high:
        return None, "BAD_RANGE"
    return value, None


def decode_id(token):
    """Validate a file identifier such as F001."""
    if len(token) < 2 or len(token) > 7 or token[0] != "F":
        return None, "BAD_ID"
    if not token[1:].isdigit():
        return None, "BAD_ID"
    return token, None


def decode_lang(token):
    """Normalize and validate a supported source language."""
    value = token.upper()
    if value not in LANGS:
        return None, "BAD_LANGUAGE"
    return value, None


def decode_path(token):
    """Validate the compact repository path grammar."""
    allowed = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/._-")
    if len(token) == 0 or len(token) > MAX_PATH:
        return None, "BAD_PATH"
    if any(ch not in allowed for ch in token):
        return None, "BAD_PATH"
    if token.startswith("/") or token.endswith("/") or "//" in token:
        return None, "BAD_PATH"
    return token, None


def parse_pairs(tokens):
    """Parse key=value tokens into a lowercase-keyed dictionary."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in pairs:
            return None, "SYNTAX"
        pairs[key] = value
    return pairs, None
