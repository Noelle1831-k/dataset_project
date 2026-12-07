"""Tokenization and strict scalar decoding for the line protocol."""

MAX_ID_LEN = 32
MAX_INT_DIGITS = 9


def tokenize(line):
    """Split a line into whitespace-delimited tokens."""
    return line.strip().split()


def _ascii_alnum(ch):
    """Return True only for an ASCII letter or digit."""
    return ("0" <= ch <= "9") or ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def decode_uint(text):
    """Decode a non-negative decimal integer without signs or exponents."""
    if not text or len(text) > MAX_INT_DIGITS:
        return None
    for ch in text:
        if ch not in "0123456789":
            return None
    try:
        return int(text)
    except ValueError:
        return None


def decode_id(text):
    """Validate and return an identifier or None."""
    if not text or len(text) > MAX_ID_LEN:
        return None
    if not _ascii_alnum(text[0]):
        return None
    for ch in text:
        if not (_ascii_alnum(ch) or ch in "_-"):
            return None
    return text


def parse_fields(tokens):
    """Parse key=value tokens into a unique-key mapping.

    Returns (fields, error) where error is a stable protocol code.
    """
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None, "SYNTAX"
        fields[key] = value
    return fields, None


def only_keys(fields, required, optional=()):
    """Check exact key membership for a command."""
    keys = set(fields)
    allowed = set(required) | set(optional)
    if keys - allowed:
        return False
    return all(key in fields for key in required)
