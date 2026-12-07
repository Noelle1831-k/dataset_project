"""Tokenizing and validation helpers for the dice tower CLI."""

ERR_UNKNOWN = "ERR UNKNOWN_CMD"
ERR_ARGS = "ERR ARGS"
ERR_NUM = "ERR NUM"
ERR_NOT_FOUND = "ERR NOT_FOUND"
ERR_NO_INIT = "ERR NO_INIT"


def tokenize(line):
    """Split a raw input line into whitespace-separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Parse a strictly-signed integer token; return None when invalid."""
    if not text:
        return None
    start = 0
    if text[0] in "+-":
        start = 1
        if len(text) == 1:
            return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def parse_uint(text):
    """Parse a non-negative integer token; return None when invalid."""
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def require_range(text, low, high):
    """Parse an integer and require it to fall inside [low, high]."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_name(text):
    """Validate a player name: printable, no whitespace, length 1..24."""
    if text is None or len(text) < 1 or len(text) > 24:
        return None
    for ch in text:
        if ch.isspace() or ch < "!" or ch > "~":
            return None
    return text


def expect_arity(tokens, low, high):
    """Check argument count (tokens includes the command word)."""
    count = len(tokens) - 1
    return count >= low and count <= high


def normalize_command(token):
    """Commands are matched case-insensitively against upper-case names."""
    return token.upper()


def split_head(tokens):
    """Return (command, rest) for an already tokenized line."""
    if not tokens:
        return "", []
    return normalize_command(tokens[0]), tokens[1:]


def is_blank(line):
    """True when the line holds nothing but whitespace."""
    return len(line.strip()) == 0
