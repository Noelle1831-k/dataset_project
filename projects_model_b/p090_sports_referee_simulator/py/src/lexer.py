"""Line tokenizer and typed field decoders for the referee protocol."""
import re

KEY_VALUE = re.compile(r"^([A-Za-z][A-Za-z0-9_]*)=(\S+)$")
TEAM_ID = re.compile(r"^[a-z0-9]{1,16}$")
INT_TOKEN = re.compile(r"^\d{1,9}$")


class LexError(Exception):
    """Carries an ERR code plus offending token."""

    def __init__(self, code, detail=""):
        Exception.__init__(self, code)
        self.code = code
        self.detail = detail


def split_line(raw):
    """Split a raw stdin line into command word and argument tokens."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def decode_pairs(tokens, allowed):
    """Decode key=value tokens into a dict restricted to allowed keys."""
    fields = {}
    for token in tokens:
        match = KEY_VALUE.match(token)
        if match is None:
            raise LexError("SYNTAX", token)
        key = match.group(1).lower()
        if key not in allowed:
            raise LexError("UNKNOWN", key)
        if key in fields:
            raise LexError("DUP", key)
        fields[key] = match.group(2)
    return fields


def decode_int(fields, key, low, high):
    """Decode a bounded non-negative integer field, else raise ARG/RANGE."""
    if key not in fields:
        raise LexError("ARG", key)
    token = fields[key]
    if INT_TOKEN.match(token) is None:
        raise LexError("ARG", token)
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("RANGE", token)
    return value


def decode_team(fields, key):
    """Decode a lower-case team identifier."""
    if key not in fields:
        raise LexError("ARG", key)
    token = fields[key]
    if TEAM_ID.match(token) is None:
        raise LexError("ARG", token)
    return token


def decode_choice(fields, key, choices):
    """Decode an enumerated upper-case word field."""
    if key not in fields:
        raise LexError("ARG", key)
    token = fields[key].upper()
    if token not in choices:
        raise LexError("ARG", token)
    return token


def decode_exact(tokens, names):
    """Require the token list length to match the declared field count."""
    if len(tokens) != len(names):
        raise LexError("SYNTAX", str(len(tokens)))
    return True
