"""Strict tokenizing and integer parsing helpers for the assembly engine.

Every helper is total: malformed input yields None instead of an exception.
"""


def split_line(line):
    """Split a protocol line on any run of ASCII whitespace."""
    return line.split()


def is_ident(text):
    """Identifiers are 1..12 ASCII alphanumerics or underscores."""
    if len(text) < 1 or len(text) > 12:
        return False
    for ch in text:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_int(text):
    """Parse an optional-signed decimal integer, bounded to +/-1e9."""
    if not text:
        return None
    start = 0
    if text[0] == "-" or text[0] == "+":
        start = 1
    if start >= len(text) or len(text) - start > 10:
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def parse_range(text, lo, hi):
    """Parse and clamp-check an integer against an inclusive interval."""
    value = parse_int(text)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def has_args(tokens, count):
    """Return True when the token vector has exactly count entries."""
    return len(tokens) == count
