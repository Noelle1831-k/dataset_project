"""Line tokenizer and typed field decoding for the travel engine."""

import re

FIELD_RE = re.compile(r"([a-z_]+)=([^=]*)$")


class LexError(Exception):
    """Raised when a line cannot be split into a command and key=value pairs."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return (verb, raw_fields) for one non-blank input line."""
    text = line.strip()
    if not text:
        return None, {}
    chunks = text.split()
    verb = chunks[0].upper()
    fields = {}
    for chunk in chunks[1:]:
        found = FIELD_RE.match(chunk)
        if found is None:
            raise LexError("SYNTAX")
        key = found.group(1)
        if key in fields:
            raise LexError("DUP_KEY")
        fields[key] = found.group(2)
    return verb, fields


def take_int(fields, key, default=None):
    """Decode one integer field with an optional fallback."""
    if key not in fields:
        if default is None:
            raise LexError("MISSING_" + key.upper())
        return default
    return to_int(fields[key])


def to_int(text):
    """Parse a strict base-10 integer with explicit sign handling."""
    if text == "":
        raise LexError("BAD_INT")
    body = text[1:] if text[:1] in ("+", "-") else text
    if body == "" or not body.isdigit():
        raise LexError("BAD_INT")
    value = int(body)
    return -value if text[:1] == "-" else value


def take_word(fields, key, default=None):
    """Decode a non-empty alphanumeric identifier field."""
    if key not in fields:
        if default is None:
            raise LexError("MISSING_" + key.upper())
        return default
    return check_word(fields[key])


def check_word(text):
    """Validate an identifier: letters, digits, underscore and dash only."""
    if text == "":
        raise LexError("BAD_WORD")
    for ch in text:
        if not (ch.isalnum() or ch in "_:-"):
            raise LexError("BAD_WORD")
    return text


def take_enum(fields, key, allowed, default=None):
    """Decode an enumerated token, upper-casing it first."""
    if key not in fields:
        if default is None:
            raise LexError("MISSING_" + key.upper())
        return default
    token = fields[key].upper()
    if token not in allowed:
        raise LexError("BAD_ENUM")
    return token


def clamp(value, low, high):
    """Clamp an integer into the inclusive range [low, high]."""
    if value < low:
        return low
    if value > high:
        return high
    return value
