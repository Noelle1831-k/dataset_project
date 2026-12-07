"""Whitespace line tokenizer and strict typed decoders."""
import re

MAX_INT_DIGITS = 12
MAX_VALUE_LEN = 64
ID_RE = re.compile(r"[A-Za-z0-9_-]{1,32}\Z")
KEY_RE = re.compile(r"[a-z0-9_]{1,32}\Z")
LANG_RE = re.compile(r"[a-z]{2,6}\Z")


def tokenize(line):
    """Return ((command, pairs), None) or (None, error_code)."""
    parts = line.split()
    if not parts:
        return None, None
    command = parts[0]
    if not command.isalpha() or command != command.upper():
        return None, "SYNTAX"
    if len(parts) > 17:
        return None, "SYNTAX"
    pairs = []
    seen = set()
    for raw in parts[1:]:
        if raw.count("=") != 1:
            return None, "SYNTAX"
        key, value = raw.split("=", 1)
        if not key or not value or not KEY_RE.fullmatch(key):
            return None, "SYNTAX"
        if len(raw) > MAX_VALUE_LEN:
            return None, "RANGE"
        if key in seen:
            return None, "DUP_ARG"
        seen.add(key)
        pairs.append((key, value))
    return (command, pairs), None


def decode_int(text, low, high):
    """Decode a bounded decimal integer without overflow."""
    if not text:
        return None, "TYPE"
    sign = 1
    body = text
    if body[0] in "+-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body or not body.isdigit():
        return None, "TYPE"
    if len(body) > MAX_INT_DIGITS:
        return None, "RANGE"
    value = sign * int(body)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def decode_id(text):
    """Validate the track identifier alphabet and length."""
    if not ID_RE.fullmatch(text):
        return None, "TYPE"
    return text, None


def decode_lang(text):
    """Validate and preserve a two-to-six-letter language code."""
    if not LANG_RE.fullmatch(text):
        return None, "TYPE"
    return text, None
