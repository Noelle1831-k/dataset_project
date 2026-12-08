"""Tokenizer, typed decoders and bounds validators for the analyzer CLI."""

import re

VALUE_MIN = -1000000000
VALUE_MAX = 1000000000
ROLLBACK_MAX = 1000
TOP_K_MIN = 1
TOP_K_MAX = 64

_ID_RE = re.compile(r"^[a-z0-9_-]{1,16}$")
_LABEL_RE = re.compile(r"^[A-Za-z0-9_.:-]{1,24}$")
_INT_RE = re.compile(r"^-?[0-9]{1,10}$")


def tokenize(line):
    """Split one protocol line; blank input yields an empty token list."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def decode_int(token):
    """Decode a bounded signed integer token, or None when malformed."""
    if not _INT_RE.match(token):
        return None
    value = int(token)
    if value < VALUE_MIN or value > VALUE_MAX:
        return None
    return value


def decode_in(token, lo, hi):
    """Decode an integer restricted to the inclusive window [lo, hi]."""
    value = decode_int(token)
    if value is None or value < lo or value > hi:
        return None
    return value


def is_id(token):
    """Validate a dataset identifier shape (no registry lookup here)."""
    return _ID_RE.match(token) is not None


def is_label(token):
    """Validate a dataset label shape."""
    return _LABEL_RE.match(token) is not None
