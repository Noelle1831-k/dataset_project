"""Lexical helpers for the TaskTracker line protocol."""


def split_tokens(line):
    """Split a protocol line on whitespace."""
    return line.strip().split()


def parse_uint(text, low, high):
    """Decode a bounded unsigned integer; return (value, error_code)."""
    if len(text) == 0:
        return 0, "SYNTAX"
    if not text.isdigit():
        return 0, "SYNTAX"
    value = 0
    for ch in text:
        digit = ord(ch) - 48
        value = value * 10 + digit
        if value > high:
            return 0, "RANGE"
    if value < low:
        return 0, "RANGE"
    return value, None


def parse_pair(token):
    """Decode a key=value assignment; return (key, value) or None."""
    pos = token.find("=")
    if pos <= 0 or pos == len(token) - 1:
        return None
    key = token[:pos]
    value = token[pos + 1:]
    if "=" in value:
        return None
    return key, value


def command_word(tokens):
    """Return the routing word for an exact, case-sensitive token list."""
    if len(tokens) == 0:
        return ""
    return tokens[0]
